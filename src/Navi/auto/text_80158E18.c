#include "types.h"
extern "C" void fn_80166FC4(void*, void*);
extern "C" void fn_80166B70(void*, u32);
extern "C" void fn_80166C08(void*, int);
extern "C" void* fn_8015D0B8(void*, s16);
extern "C" char* lbl_802FF548;
extern u32 JKRHeap_sCurrentHeap;
extern char lbl_802971B4[];
#include "dolphin/os/OSFastCast.h"
extern "C" int fn_8015CAD4(void* p, u32 r4, s32 r5);
extern "C" u8* fn_8015C57C(u8* p, u32 size, u8 a, u8 b, u8 c, u8 flags);
extern "C" void fn_8015BC38(u8* list, u8* node);
extern "C" void fn_8015BBEC(u8* list, u8* node, u8* prev, u8* next);
extern "C" void fn_8015BB50(char* p, char* q);
extern "C" int fn_8015CBAC(void* p, u32 r4, s32 r5);
extern "C" void fn_8011C9EC(const char*, int, const char*, ...);
extern char lbl_80297240[];
extern char lbl_80297250[];
extern char lbl_802FE168;
extern char lbl_80297218[];
extern char lbl_802FE16C;
extern char lbl_802FE174;
extern char lbl_802FE17C;
extern char lbl_802FE184;
extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
extern "C" void fn_80123F9C(const char*);

// JKRExpHeap::CMemBlock: the header in front of each block of an expanding heap.
struct NaviJKRExpHeapBlock {
    /* 0x00 */ u16 magic; // 'HM' (0x484d)
    /* 0x02 */ u8 flags;  // bit 7: temporary block, the rest: alignment
    /* 0x03 */ u8 groupId;
    /* 0x04 */ u32 size;
    /* 0x08 */ NaviJKRExpHeapBlock* prev;
    /* 0x0C */ NaviJKRExpHeapBlock* next;
}; // size 0x10

// View of JKRExpHeap (JSystem/JKernel/JKRHeap.h).
struct NaviJKRExpHeap {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool check();
    /* 0x04 */ u8 unk_0x04[0x14];
    /* 0x18 */ u8 mutex[0x18];
    /* 0x30 */ u32 start;
    /* 0x34 */ u32 end;
    /* 0x38 */ u32 heapSize;
    /* 0x3C */ u8 unk_0x3C[0x3c];
    /* 0x78 */ NaviJKRExpHeapBlock* freeHead;
    /* 0x7C */ NaviJKRExpHeapBlock* freeTail;
    /* 0x80 */ NaviJKRExpHeapBlock* usedHead;
    /* 0x84 */ NaviJKRExpHeapBlock* usedTail;
};

// The JKRExpHeap strings in lbl_80297218, from the ones its dump functions print on.
struct NaviJKRExpHeapStrings {
    /* 0x000 */ char unk_0x000[0x1b0];
    /* 0x1B0 */ char dumpHeader[0x38];
    /* 0x1E8 */ char usedBlocks[0x10];
    /* 0x1F8 */ char invalidBlock[0x3c];
    /* 0x234 */ char block[0x28];
    /* 0x25C */ char freeBlocks[0x10];
    /* 0x26C */ char total[1];
};
extern "C" void fn_80123EC0(const char*, ...);
extern "C" u32 fn_80159E0C(void* p, u32 r4);
extern "C" void* fn_80159BE0(u32 size, u32 r4, void* p);
extern "C" void* fn_8015C89C(void* p, void* p2, u32 size, void* r6, void* r7);
extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BE47C(void*);
extern "C" void fn_8015A48C(void*);
extern "C" void fn_80124034(const char* fmt, ...);
extern "C" void fn_801BDDBC(void* p, void* data, u32 count);
extern "C" void JSUPtrList_append(void* p, void* p2);
extern u8 lbl_802EE20C[];
extern char lbl_8029765C[];
extern char lbl_80297690[];
extern char lbl_802979B8[];
extern "C" int fn_801C0288(void* p);
extern "C" void fn_801C0E4C(void* p);
extern "C" void OSCancelThread(void* p);
extern char lbl_8029783C[];
extern void* lbl_802977D0[];
extern "C" void* JKRDisposer_construct(void* p);
extern "C" void fn_80166B58(void* a, void* b);
extern "C" void fn_80166C70(void* list);
extern "C" void OSInitMutex(void* mutex);
extern "C" u32 fn_80159B94(u32 param_1);
extern "C" u32 fn_80159BA4(u32 param_1);
extern "C" void fn_8015A60C(void);
extern u32 lbl_802FF54C;
extern u8 lbl_802FF550;
extern u8 lbl_802FE140;
extern "C" void fn_8015D3E4(void* p, u32 a, u32 b, u32 c);
extern "C" void fn_8015D374(u8* p, void* r4, u32 r5);
struct VObj_80088CF8;
extern "C" void fn_8015D474(VObj_80088CF8* obj);
extern "C" void fn_801C0884(void*, void*, void*, void*, u32, u32, s32);
struct VObj_8003B920 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
};

struct VObj_80159E0C {
virtual void m0();
virtual void m1();
virtual void m2();
virtual void m3();
virtual void m4();
virtual void m5();
virtual void m6();
virtual void m7();
virtual void m8();
virtual void m9();
virtual void m10();
virtual void m11();
virtual void m12();
virtual void m13();
virtual u32 m14();
virtual u32 m15();
};

struct VObj_80088CF8 {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
};

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80158e18-0x8015db8c (138 functions). split_file divides it into the game's real files.

extern void* lbl_8029796C[];
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void JKRHeap_free(void*, int);
struct Unk8015AD64 {
    virtual void vf08(int);
};
struct Unk802FF544 {
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual int vf24(int, int);
};
extern "C" void fn_80159DB4(void);
extern u32 JKRHeap_sSystemHeap;
extern char lbl_802979A4[];
extern u32 lbl_802FF580;
extern "C" void* OSGetArenaLo(void);
extern "C" void* OSGetArenaHi(void);
extern "C" void OSSetArenaLo(void*);
extern "C" void OSSetArenaHi(void*);
extern "C" char* fn_801BBE50(char*, char*, void*);
extern char* lbl_802FF554;
extern char* lbl_802FF558;
extern char* lbl_802FF55C;
extern char* lbl_802FF560;
extern u32 lbl_802FF564;
#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline on
extern "C" void fn_80158E18(u32* p) {
    u32 mode = 0;
    u32 cnt0 = 0;
    u32 cnt1 = 0;
    u32 w0 = 0;
    u32 flags = 0;
    u32 w1 = 1;
    u32 w2 = 0;
    u32 f10 = 0;
    u32 f11 = 0;
    u32 f12 = 0;
    u32 f31 = 0;
    u32 f30 = 0;
    u32 f29 = 0;
    u32 f28 = 0;
    u32 f27 = 0;
    u32 f26 = 0;
    u32 f25 = 0;
    u32 cmd;

    while ((cmd = p[0]) != 0xff) {
        switch (cmd) {
        case 0:
            w0 = p[1];
            break;
        case 1:
            flags = (flags & ~1) | p[1];
            break;
        case 2:
            flags = (flags & ~2) | (p[1] << 1);
            break;
        case 3:
            flags = (flags & ~4) | (p[1] << 2);
            break;
        case 4:
            flags = (flags & ~8) | (p[1] << 3);
            break;
        case 5:
            flags = (flags & ~16) | (p[1] << 4);
            break;
        case 6:
            flags = (flags & ~32) | (p[1] << 5);
            break;
        case 7:
            flags = (flags & ~64) | (p[1] << 6);
            break;
        case 8:
            flags = (flags & ~128) | (p[1] << 7);
            break;
        case 9:
            w1 = p[1];
            break;
        case 10: {
            u32 d = p[1];
            if (d != 0) {
                w2 = d;
                mode = 1;
            }
            break;
        }
        case 11: {
            u32 d = p[1];
            if (d != 0) {
                w2 = d;
                mode = 2;
            }
            break;
        }
        case 12:
            f10 = p[1];
            cnt0 += f10 != 0;
            break;
        case 13:
            f11 = p[1];
            cnt0 += f11 != 0;
            break;
        case 14:
            f12 = p[1];
            cnt1 += f12 != 0;
            break;
        case 15:
            f31 = p[1];
            cnt1 += f31 != 0;
            break;
        case 16:
            f30 = p[1];
            cnt1 += f30 != 0;
            break;
        case 17:
            f29 = p[1];
            cnt1 += f29 != 0;
            break;
        case 18:
            f28 = p[1];
            cnt1 += f28 != 0;
            break;
        case 19:
            f27 = p[1];
            cnt1 += f27 != 0;
            break;
        case 20:
            f26 = p[1];
            cnt1 += f26 != 0;
            break;
        case 21:
            f25 = p[1];
            cnt1 += f25 != 0;
            break;
        case 22:
        case 23:
        case 24:
        case 25:
            break;
        }
        p += 2;
    }

    w0 |= flags << 1;
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = 0x50;
    *(volatile u32*)0xCC008000 = (f11 << 15) | (f10 << 13) | (w2 << 11) | (w1 << 9) | w0;
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = 0x60;
    *(volatile u32*)0xCC008000 = (f25 << 14) | (f26 << 12) | (f27 << 10) | (f28 << 8) | (f29 << 6) | (f30 << 4) | (f31 << 2) | f12;
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 0;
    *(volatile u16*)0xCC008000 = 0x1008;
    *(volatile u32*)0xCC008000 = (cnt1 << 4) | cnt0 | (mode << 2);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80159138(u32 fmt, int* p) {
    u32 posCnt = 1, posType = 4, posFrac = 0;
    u32 nrmCnt = 0, nrmType = 4, nbt = 0;
    u32 col0Cnt = 1, col0Type = 5;
    u32 col1Cnt = 1, col1Type = 5;
    u32 tex0Cnt = 1, tex0Type = 4, tex0Frac = 0;
    u32 tex1Cnt = 1, tex1Type = 4, tex1Frac = 0;
    u32 tex2Cnt = 1, tex2Type = 4, tex2Frac = 0;
    u32 tex3Cnt = 1, tex3Type = 4, tex3Frac = 0;
    u32 tex4Cnt = 1, tex4Type = 4, tex4Frac = 0;
    u32 tex5Cnt = 1, tex5Type = 4, tex5Frac = 0;
    u32 tex6Cnt = 1, tex6Type = 4, tex6Frac = 0;
    u32 tex7Cnt = 1, tex7Type = 4, tex7Frac = 0;
    for (; p[0] != 255; p += 4) {
        switch (p[0]) {
        case 9:
            posCnt = p[1];
            posType = p[2];
            posFrac = ((u8*)p)[12];
            break;
        case 10:
        case 25:
            nrmType = p[2];
            if (p[1] == 2) {
                nrmCnt = 1;
                nbt = 1;
            } else {
                nrmCnt = p[1];
                nbt = 0;
            }
            break;
        case 11:
            col0Cnt = p[1];
            col0Type = p[2];
            break;
        case 12:
            col1Cnt = p[1];
            col1Type = p[2];
            break;
        case 13:
            tex0Cnt = p[1];
            tex0Type = p[2];
            tex0Frac = ((u8*)p)[12];
            break;
        case 14:
            tex1Cnt = p[1];
            tex1Type = p[2];
            tex1Frac = ((u8*)p)[12];
            break;
        case 15:
            tex2Cnt = p[1];
            tex2Type = p[2];
            tex2Frac = ((u8*)p)[12];
            break;
        case 16:
            tex3Cnt = p[1];
            tex3Type = p[2];
            tex3Frac = ((u8*)p)[12];
            break;
        case 17:
            tex4Cnt = p[1];
            tex4Type = p[2];
            tex4Frac = ((u8*)p)[12];
            break;
        case 18:
            tex5Cnt = p[1];
            tex5Type = p[2];
            tex5Frac = ((u8*)p)[12];
            break;
        case 19:
            tex6Cnt = p[1];
            tex6Type = p[2];
            tex6Frac = ((u8*)p)[12];
            break;
        case 20:
            tex7Cnt = p[1];
            tex7Type = p[2];
            tex7Frac = ((u8*)p)[12];
            break;
        }
    }
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = fmt + 0x70;
    *(volatile u32*)0xCC008000 = ((nbt << 31) | ((1U << 30) | ((tex0Frac << 25) | ((tex0Type << 22) | ((tex0Cnt << 21) | ((col1Type << 18) | ((col1Cnt << 17) | ((col0Type << 14) | ((col0Cnt << 13) | ((nrmType << 10) | ((nrmCnt << 9) | ((posFrac << 4) | (posCnt | (posType << 1))))))))))))));
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = fmt + 0x80;
    *(volatile u32*)0xCC008000 = ((1U << 31) | ((tex4Type << 28) | ((tex4Cnt << 27) | ((tex3Frac << 22) | ((tex3Type << 19) | ((tex3Cnt << 18) | ((tex2Frac << 13) | ((tex2Type << 10) | ((tex2Cnt << 9) | ((tex1Frac << 4) | (tex1Cnt | (tex1Type << 1))))))))))));
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = fmt + 0x90;
    *(volatile u32*)0xCC008000 = ((tex7Frac << 27) | ((tex7Type << 24) | ((tex7Cnt << 23) | ((tex6Frac << 18) | ((tex6Type << 15) | ((tex6Cnt << 14) | ((tex5Frac << 9) | ((tex5Type << 6) | (tex4Frac | (tex5Cnt << 5))))))))));
}
#pragma pop

extern "C" void fn_8015949C(int attr, u32 base, u8 stride)
{
    int idx;
    if (attr == 0x19) {
        idx = 1;
    } else {
        idx = attr - 9;
    }
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = idx + 0xA0;
    *(volatile u32*)0xCC008000 = base - 0x80000000;
    *(volatile u8*)0xCC008000 = 8;
    *(volatile u8*)0xCC008000 = idx + 0xB0;
    *(volatile u32*)0xCC008000 = stride;
}

extern "C" void fn_801594E0(unsigned int idx, unsigned char* c) {
    *(volatile unsigned char*)0xCC008000 = 0x10;
    *(volatile unsigned short*)0xCC008000 = 0;
    *(volatile unsigned short*)0xCC008000 = 0x100C + (idx & 1);
    *(volatile unsigned int*)0xCC008000 = (c[0] << 24) | (c[1] << 16) | (c[2] << 8) | c[3];
}

extern "C" void fn_80159528(int type, int src, int dst, int op, u8 a, u8 b, u8 c) {
    u8 en = 0;
    *(volatile u8*)0xCC008000 = 0x61;
    if (type == 1 || type == 3) {
        en = 1;
    }
    *(volatile u32*)0xCC008000 = en | ((type == 2) << 1) | (c << 2) | (a << 3) | (b << 4) | (dst << 5) | (src << 8) | ((type == 3) << 11) | (op << 12) | 0x41000000;
}

extern "C" void fn_801595B0(int id, unsigned char* p) {
    u32 reg0 = p[0] | (p[3] << 12) | ((id * 2 + 0xe0) << 24);
    u32 reg1 = p[2] | (p[1] << 12) | ((id * 2 + 0xe1) << 24);
    *(volatile unsigned char*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg0;
    *(volatile unsigned char*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg1;
    *(volatile unsigned char*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg1;
    *(volatile unsigned char*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg1;
}

extern "C" void fn_80159608(int id, short* p) {
    u32 reg;
    reg = (p[0] & 0x7ff) | ((p[3] & 0x7ff) << 12) | ((id * 2 + 0xe0) << 24);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg;
    reg = (p[2] & 0x7ff) | ((p[1] & 0x7ff) << 12) | ((id * 2 + 0xe1) << 24);
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg;
    *(volatile u8*)0xCC008000 = 0x61;
    *(volatile u32*)0xCC008000 = reg;
}

extern "C" void fn_80159668(float* m, u32 id) {
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 0xb;
    *(volatile u16*)0xCC008000 = (u16)(id << 2);
    {
        float f = m[0];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[1];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[2];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[3];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[4];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[5];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[6];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[7];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[8];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[9];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[10];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
    {
        float f = m[11];
        *(volatile u32*)0xCC008000 = *(u32*)&f;
    }
}

extern "C" void fn_80159750(float* m, int id) {
    volatile unsigned char* fifo = (volatile unsigned char*)0xCC008000;
    float f;
    *(volatile unsigned char*)0xCC008000 = 0x10;
    *(volatile unsigned short*)0xCC008000 = 8;
    *(volatile unsigned short*)0xCC008000 = id * 3 + 0x400;
    f = m[0]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&f;
    { float g = m[1]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&g; }
    { float g = m[2]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&g; }
    { float g = m[4]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&g; }
    { float g = m[5]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&g; }
    { float g = m[6]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&g; }
    { float g = m[8]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&g; }
    { float g = m[9]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&g; }
    { float g = m[10]; *(volatile unsigned int*)0xCC008000 = *(unsigned int*)&g; }
    (void)fifo;
}

#pragma dont_inline on
extern "C" void fn_8015980C(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 b0, u32 b1, u32 b2, u32 b3) {
    u32 regA;
    u32 regB;
    u8 cmd = 0x08;
    regA = a0 | (a1 << 6) | (a2 << 12) | (a3 << 18) | (a4 << 24);
    *(volatile u8*)0xCC008000 = cmd;
    *(volatile u8*)0xCC008000 = 0x30;
    *(volatile u32*)0xCC008000 = regA;
    regB = b0 | (b1 << 6) | (b2 << 12) | (b3 << 18);
    *(volatile u8*)0xCC008000 = cmd;
    *(volatile u8*)0xCC008000 = 0x40;
    *(volatile u32*)0xCC008000 = regB;
    *(volatile u8*)0xCC008000 = 0x10;
    *(volatile u16*)0xCC008000 = 1;
    *(volatile u16*)0xCC008000 = 0x1018;
    *(volatile u32*)0xCC008000 = regA;
    *(volatile u32*)0xCC008000 = regB;
}

#pragma push
#pragma dont_inline off
extern "C" void* fn_801598A4(void* p, void* data, u32 size, void* parent, u32 errorFlag) {
    JKRDisposer_construct(p);
    *(void**)p = lbl_802971B4;
    fn_80166C70((void*)((u32)p + 0x40));
    fn_80166B58((u8*)((u32)p + 0x40) + 0xc, p);
    fn_80166C70((u8*)p + 0x5c);
    OSInitMutex((u8*)p + 0x18);
    *(u32*)((u8*)p + 0x38) = size;
    *(u8**)((u8*)p + 0x30) = (u8*)data;
    *(u8**)((u8*)p + 0x34) = (u8*)data + size;
    if (parent == 0) {
        fn_80159B94((u32)p);
        fn_80159BA4((u32)p);
    } else {
        u8* link = (u8*)p + 0x40;
        if (link) {
            link += 0xc;
        }
        JSUPtrList_append((u8*)parent + 0x40, link);
        if (JKRHeap_sSystemHeap == (u32)lbl_802FF548) {
            fn_80159B94((u32)p);
        }
        if (JKRHeap_sCurrentHeap == (u32)lbl_802FF548) {
            fn_80159BA4((u32)p);
        }
    }
    *((u8*)p + 0x68) = errorFlag;
    if (*((u8*)p + 0x68) == 1 && lbl_802FF54C == 0) {
        lbl_802FF54C = (u32)fn_8015A60C;
    }
    *((u8*)p + 0x3c) = lbl_802FE140;
    *((u8*)p + 0x3d) = lbl_802FF550;
    *((u8*)p + 0x69) = 0;
    return p;
}
#pragma pop
extern "C" void* fn_801599D0(void* self, int del) {
    s16 flag = del;
    if (self) {
        char* p = (char*)self;
        *(void**)p = lbl_802971B4;
        char* tree = p + 0x40;
        void* parent = *(void**)(p + 0x50);
        if (tree) fn_80166FC4(parent, tree + 0xc);
        char* child = *(char**)(lbl_802FF548 + 0x40);
        if (child) child -= 0xc;
        if (JKRHeap_sCurrentHeap == (u32)p)
            JKRHeap_sCurrentHeap = child == 0 ? (u32)lbl_802FF548 : *(u32*)(child + 0xc);
        if (JKRHeap_sSystemHeap == (u32)p)
            JKRHeap_sSystemHeap = child == 0 ? (u32)lbl_802FF548 : *(u32*)(child + 0xc);
        if (p + 0x5c) fn_80166C08(p + 0x5c, 0);
        if (p + 0x40) {
            if (p + 0x4c) fn_80166B70(p + 0x4c, 0);
            if (p + 0x40) fn_80166C08(p + 0x40, 0);
        }
        fn_8015D0B8(p, 0);
        if (flag > 0) fn_8015AB1C(p);
    }
    return self;
}

#pragma dont_inline reset
extern "C" int fn_80159AE4(char** outStart, int* outSize, void* arg) {
    char* lo = (char*)OSGetArenaLo();
    char* hi = (char*)OSGetArenaHi();
    if (lo == hi) {
        return 0;
    }
    lo = (char*)(((u32)fn_801BBE50(lo, hi, arg) + 0x1f) & ~0x1f);
    hi = (char*)((u32)hi & ~0x1f);
    lbl_802FF554 = (char*)0x80000000;
    lbl_802FF558 = lo;
    lbl_802FF55C = lo;
    lbl_802FF560 = hi;
    lbl_802FF564 = *(u32*)0x80000028;
    OSSetArenaLo(hi);
    OSSetArenaHi(hi);
    *outStart = lo;
    *outSize = hi - lo;
    return 1;
}
#pragma pop

extern "C" u32 fn_80159B94(u32 param_1) {
    u32 old = JKRHeap_sSystemHeap;
    JKRHeap_sSystemHeap = param_1;
    return old;
}

extern u32 JKRHeap_sCurrentHeap;
extern "C" u32 fn_80159BA4(u32 param_1) {
    u32 old = JKRHeap_sCurrentHeap;
    JKRHeap_sCurrentHeap = param_1;
    return old;
}

extern "C" void fn_80159BB4(VObj_8003B920* obj) {
    obj->m6();
}

extern "C" void* JKRHeap_alloc(void* p, u32 size, u32 align);
#pragma dont_inline on
extern "C" void* fn_80159BE0(u32 size, u32 align, void* p) {
    if (p != 0) {
        return JKRHeap_alloc(p, size, align);
    }
    if (JKRHeap_sCurrentHeap != 0) {
        return JKRHeap_alloc((void*)JKRHeap_sCurrentHeap, size, align);
    }
    return 0;
}

#pragma dont_inline reset
extern "C" void* JKRHeap_alloc(void* p, u32 size, u32 align) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual void* v7(u32, u32);
    };
    return ((Obj*)p)->v7(size, align);
}

extern "C" char* lbl_802FF548;
extern "C" void* JKRHeap_findFromRoot(void* ptr);
extern "C" void fn_80159CB4(void* heap, void* p);
#pragma push
#pragma dont_inline on
extern "C" void JKRHeap_free(void* p, int heap) {
    void* h = (void*)heap;
    if (h == 0) {
        h = JKRHeap_findFromRoot(p);
        if (h == 0) {
            return;
        }
    }
    fn_80159CB4(h, p);
}
#pragma pop

extern "C" void fn_80159CB4(void* heap, void* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(void*);
    };
    ((Obj*)heap)->v8(p);
}

extern "C" void fn_80159CE0(void* p) {
    while (*(void**)((u8*)p + 0x5c) != 0) {
        Unk8015AD64* obj = **(Unk8015AD64***)((u8*)p + 0x5c);
        obj->vf08(-1);
    }
}

extern "C" void fn_80159D30(void* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14();
    };
    ((Obj*)p)->v9();
}

extern "C" s32 fn_80159D5C(void* p, void* a, s32 b) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual s32 v12(); virtual void v13(); virtual void v14();
    };
    return ((Obj*)p)->v12();
}

extern "C" void fn_80159D88(void* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14();
    };
    ((Obj*)p)->v13();
}

extern "C" u32 fn_80159DE0(void* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
        virtual u32 v16();
    };
    return ((Obj*)p)->v16();
}

extern "C" u32 fn_80159E0C(void* p, u32 align) {
    u32 a = ((VObj_80159E0C*)p)->m15();
    u32 b = ((VObj_80159E0C*)p)->m14();
    u32 m = align - 1;
    u32 off = m & (align - (a & 0xf));
    m = ~m;
    return m & (b - off);
}

extern "C" void* fn_80159EEC(char* heap, void* ptr);
extern "C" void* fn_8015A168(char* heap, void* ptr);
#pragma dont_inline on
extern "C" void* JKRHeap_findFromRoot(void* ptr) {
    void* ret;
    if (lbl_802FF548 == 0) {
        ret = 0;
    } else if (*(void**)(lbl_802FF548 + 0x30) <= ptr && ptr < *(void**)(lbl_802FF548 + 0x34)) {
        ret = fn_80159EEC(lbl_802FF548, ptr);
    } else {
        ret = fn_8015A168(lbl_802FF548, ptr);
    }
    return ret;
}

extern "C" void* fn_8015ABF8(void*);
extern "C" void* fn_8015ABE4(void*);
typedef void* NaviHeapIter; // JSUTreeIterator<JKRHeap>: the tree node it is at
typedef NaviHeapIter NaviHeapIterStep;
typedef void* NaviHeapTreePtr;
extern "C" NaviHeapTreePtr fn_8015ABAC(void* tree);
typedef bool NaviHeapIterBool;
extern "C" NaviHeapIterBool fn_8015AB94(NaviHeapIter*, NaviHeapTreePtr);
extern "C" void fn_8015ABDC(void**, void*);
extern "C" void* fn_8015ABD0(void**);
extern "C" void fn_8015ABB4(NaviHeapIterStep*);
extern "C" char* fn_8000BF04(void*);
extern "C" char* fn_8000BEE0(void*);
extern "C" char* fn_8000BECC(void*);
extern "C" int fn_8015A3E4(void* heap, u32 start, u32 size) {
    struct HeapObj {
        virtual void vf8(int);
    };
    struct Node {
        HeapObj* obj; u32 unk4; u32 unk8; Node* next;
    };
    Node* prev = 0;
    u32 end = start + size;
    Node* n = *(Node**)((u8*)heap + 0x5c);
    while (n != 0) {
        HeapObj* o = n->obj;
        if (start <= (u32)o && (u32)o < end) {
            o->vf8(-1);
            if (prev == 0) {
                n = *(Node**)((u8*)heap + 0x5c);
            } else {
                n = prev->next;
            }
        } else {
            prev = n;
            n = n->next;
        }
    }
    return 0;
}

#pragma dont_inline on
extern "C" void fn_8015A530(void* p) {
    while (*(void**)((u8*)p + 0x5c) != 0) {
        Unk8015AD64* obj = **(Unk8015AD64***)((u8*)p + 0x5c);
        obj->vf08(-1);
    }
}
#pragma dont_inline reset

extern "C" void fn_8015A580(u32* dst, u32* src, u32 size) {
    u32 n = (size + 3) >> 2;
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

extern "C" u8 fn_8015A644(u8* p, u8 v) {
    u8 old = p[0x68];
    p[0x68] = v;
    return old;
}

extern "C" void fn_8015A60C(void);
extern u32 lbl_802FF54C;
extern "C" u32 fn_8015A654(u32 param_1) {
    u32 old = lbl_802FF54C;
    if (param_1 == 0) {
        param_1 = (u32)fn_8015A60C;
    }
    lbl_802FF54C = param_1;
    return old;
}

extern "C" int __nw__FUl(int a) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual int v8(int, int);
    };
    if (JKRHeap_sCurrentHeap != 0) {
        return ((Obj*)JKRHeap_sCurrentHeap)->v8(a, 4);
    }
    return 0;
}

extern "C" int __nw__FUli(int a, int b) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual int v8(int, int);
    };
    if (JKRHeap_sCurrentHeap != 0) {
        return ((Obj*)JKRHeap_sCurrentHeap)->v8(a, b);
    }
    return 0;
}

extern "C" int fn_8015A9A8(int a, void* p, int c) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual int v8(int);
    };
    if (p != 0) {
        return ((Obj*)p)->v8(a);
    }
    if (JKRHeap_sCurrentHeap != 0) {
        return ((Obj*)JKRHeap_sCurrentHeap)->v8(a);
    }
    return 0;
}

extern "C" int fn_8015AA14(int a) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual int v8(int, int);
    };
    if (JKRHeap_sCurrentHeap != 0) {
        return ((Obj*)JKRHeap_sCurrentHeap)->v8(a, 4);
    }
    return 0;
}

extern "C" int fn_8015AA60(int a, int b) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual int v8(int, int);
    };
    if (JKRHeap_sCurrentHeap != 0) {
        return ((Obj*)JKRHeap_sCurrentHeap)->v8(a, b);
    }
    return 0;
}

extern "C" int fn_8015AAB0(int a, void* p) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6();
        virtual int v8(int);
    };
    if (p != 0) {
        return ((Obj*)p)->v8(a);
    }
    if (JKRHeap_sCurrentHeap != 0) {
        return ((Obj*)JKRHeap_sCurrentHeap)->v8(a);
    }
    return 0;
}

#pragma dont_inline on
extern "C" void fn_8015AB1C(void* p) {
    JKRHeap_free(p, 0);
}
#pragma dont_inline reset

extern "C" void JKRHeap_free(void*, int);
extern "C" void fn_8015AB40(void* p) {
    JKRHeap_free(p, 0);
}

extern "C" void fn_8015AB64() {
}

extern "C" bool fn_8015AB68(void* a, int* b, int* c) {
    return b[1] == c[1];
}

extern "C" void fn_8015AB80(void) {
}

extern "C" int fn_8015AB84()
{
	return 0;
}

extern "C" int fn_8015AB8C() {
    return 0;
}

// JSUTree<JKRHeap> and JSUTreeIterator<JKRHeap>: the inline methods JKRHeap::find walks the child heaps with.
// Tree nodes start with a JSUPtrList (0x00 first link, 0x08 number of links), then a JSUPtrLink at 0x0C.
#pragma push
#pragma dont_inline off

// JSUPtrList::getFirstLink
extern "C" inline char* fn_8000BF04(void* list) {
    return *(char**)list;
}

// JSUTree::getFirstChild
extern "C" inline char* fn_8000BEE0(void* tree) {
    char* child = fn_8000BF04(tree);
    if (child != 0) child -= 0xc;
    return child;
}

// JSUTree::getNextChild
extern "C" inline char* fn_8000BECC(void* tree) {
    char* next = *(char**)((char*)tree + 0x18);
    if (next != 0) next -= 0xc;
    return next;
}

// JSUTreeIterator::operator!=
extern "C" inline NaviHeapIterBool fn_8015AB94(NaviHeapIter* iter, NaviHeapTreePtr tree) {
    return *iter != (void*)tree;
}

// JSUTree::getEndChild
extern "C" inline NaviHeapTreePtr fn_8015ABAC(void* tree) {
    return 0;
}

// JSUTreeIterator::operator++
extern "C" void fn_8015ABB4(NaviHeapIterStep* iter) {
    *iter = fn_8000BECC(*iter);
}

// JSUTreeIterator::operator->
extern "C" inline void* fn_8015ABD0(void** iter) {
    return ((void**)*iter)[3];
}

// JSUTreeIterator::JSUTreeIterator
extern "C" inline void fn_8015ABDC(void** iter, void* tree) {
    *iter = tree;
}

// JSUTree::getObject
extern "C" inline void* fn_8000BEFC(void* tree) {
    return ((void**)tree)[3];
}

extern "C" void* fn_8015ABEC(void** p) {
    return fn_8000BEFC(*p);
}

// JSUPtrList::getNumLinks
extern "C" inline void* fn_8015ABF8(void* list) {
    return ((void**)list)[2];
}

// JSUTree::getNumChildren
extern "C" void* fn_8015ABE4(void* tree) {
    return fn_8015ABF8(tree);
}

// JKRHeap::find: the innermost heap that holds ptr, 0 when it isn't in this heap.
#pragma use_lmw_stmw off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma inline_depth(4)
#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
extern "C" void* fn_80159EEC(char* heap, void* ptr) {
    if (*(void**)(heap + 0x30) <= ptr && ptr < *(void**)(heap + 0x34)) {
        if (fn_8015ABE4(heap + 0x40) != 0) {
            struct { void* node; } iter;
            for (fn_8015ABDC(&iter.node, fn_8000BEE0(heap + 0x40)); fn_8015AB94(&iter.node, fn_8015ABAC(heap + 0x40)); fn_8015ABB4(&iter.node)) {
                void* result = fn_80159EEC((char*)fn_8015ABD0(&iter.node), ptr);
                if (result != 0) return result;
            }
        }
        return heap;
    }
    return 0;
}

// JKRHeap::findAllHeap: like find, but looks in every child heap, even when ptr isn't in this heap.
extern "C" void* fn_8015A168(char* heap, void* ptr) {
    if (fn_8015ABE4(heap + 0x40) != 0) {
        struct { void* node; } iter;
        for (fn_8015ABDC(&iter.node, fn_8000BEE0(heap + 0x40)); fn_8015AB94(&iter.node, fn_8015ABAC(heap + 0x40)); fn_8015ABB4(&iter.node)) {
            void* result = fn_8015A168((char*)fn_8015ABD0(&iter.node), ptr);
            if (result != 0) return result;
        }
    }
    if (*(void**)(heap + 0x30) <= ptr && ptr < *(void**)(heap + 0x34)) {
        return heap;
    }
    return 0;
}

typedef bool NaviSubHeapRet;
typedef void* NaviSubHeapSelf;
typedef void* NaviSubHeapArg;
extern "C" NaviSubHeapRet fn_8015A674(NaviSubHeapSelf self, NaviSubHeapArg heap) {
    if (!heap) {
        return false;
    }
    if (fn_8015ABE4((char*)self + 0x40) != 0) {
        struct { void* node; } iter;
        for (fn_8015ABDC(&iter.node, fn_8000BEE0((char*)self + 0x40)); fn_8015AB94(&iter.node, fn_8015ABAC((char*)self + 0x40)); fn_8015ABB4(&iter.node)) {
            if (fn_8015ABEC(&iter.node) == heap) {
                return true;
            }
            if (fn_8015A674(fn_8015ABEC(&iter.node), heap)) {
                return true;
            }
        }
    }
    return false;
}
#pragma pop

extern "C" int fn_80159AE4(char** start, int* size, void* arg);
extern void* lbl_802975C4[];
extern "C" void* fn_801598A4(void* p, void* data, u32 size, void* parent, u32 errorFlag);
extern "C" void fn_8015C518(void* p, int a, int b, int c, int d, int e);
extern "C" char* fn_8015ADE8(char* base, char* data, int size, int flag, void* arg);
extern "C" char* lbl_802FF548;
extern char* lbl_802FF548;
extern "C" char* fn_8015AC00(void* arg, void* arg2) {
    char* p = 0;
    if (lbl_802FF548 == 0) {
        char* start;
        int size;
        fn_80159AE4(&start, &size, arg);
        char* base = start;
        char* data = base + 0x90;
        int len = size - 0x90;
        if (base != 0) {
            base = fn_8015ADE8(base, data, len, 0, arg2);
        }
        p = base;
        lbl_802FF548 = p;
    }
    p[0x6e] = 1;
    return p;
}

extern "C" char* fn_8015AC80(u32 param_1, char* param_2, char* param_3) {
    char* iVar1;
    char* iVar2;
    char* iVar3;
    char* iVar4;
    if (param_2 == 0) {
        param_2 = lbl_802FF548;
    }
    if (param_1 == 0xffffffff) {
        param_1 = fn_80159E0C(param_2, 0x10);
    }
    param_1 = param_1 & 0xfffffff0;
    if (param_1 < 0xa0) {
        return 0;
    }
    iVar1 = (char*)fn_80159BE0(param_1, 0x10, param_2);
    iVar2 = iVar1;
    iVar4 = iVar2 + 0x90;
    if (iVar2 == 0) {
        return 0;
    }
    iVar3 = iVar2;
    if (iVar2 != 0) {
        iVar3 = fn_8015ADE8(iVar2, iVar4, (int)(param_1 - 0x90), (int)param_2, param_3);
    }
    if (iVar3 == 0) {
        JKRHeap_free(iVar2, 0);
        return 0;
    }
    *(u8*)(iVar3 + 0x6e) = 0;
    return iVar3;
}

extern "C" void fn_8015AD64(Unk8015AD64* p) {
    if (*((u8*)p + 0x6e) == 0) {
        u32 iVar = *(u32*)(*(u32*)((u8*)p + 0x50) + 0xc);
        if (iVar != 0) {
            p->vf08(-1);
            JKRHeap_free(p, iVar);
        }
    } else {
        p->vf08(-1);
    }
}

extern "C" char* fn_8015ADE8(char* p, char* param_2, int param_3, int param_4, void* param_5) {
    fn_801598A4(p, param_2, param_3, (void*)param_4, (u32)param_5);
    *(void**)p = lbl_802975C4;
    p[0x6c] = 0;
    *(u8*)(p + 0x6d) = 0xff;
    *(char**)(p + 0x78) = param_2;
    *(char**)(p + 0x7c) = *(char**)(p + 0x78);
    fn_8015C518(*(char**)(p + 0x78), 0, 0, param_3 - 0x10, 0, 0);
    *(u32*)(p + 0x80) = 0;
    *(u32*)(p + 0x84) = 0;
    return p;
}

extern void* lbl_802975C4[];
extern "C" void fn_8015A530(void*);
extern "C" void* fn_801599D0(void*, int);
extern "C" void fn_8015AB1C(void* p);
extern char lbl_80297218[];
extern "C" u8* fn_8015B004(u8* p, u32 size, u32 align);
extern "C" u8* fn_8015B260(u8* p, u32 size);
extern "C" u8* fn_8015B344(u8* p, u32 size, u32 align);
extern "C" u8* fn_8015B4A4(u8* p, u32 size);
extern "C" void* fn_8015AE80(void* p, s16 param_2) {
    if (p != nullptr) {
        *(void**)p = lbl_802975C4;
        fn_8015A530(p);
        fn_801599D0(p, 0);
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
extern "C" u8* fn_8015AEE8(u8* self, u32 size, int align) {
    u8* ptr;
    OSLockMutex(self + 0x18);
    if (size < 4) {
        size = 4;
    }
    if (align >= 0) {
        if (align <= 4) {
            ptr = fn_8015B260(self, size);
        } else {
            ptr = fn_8015B004(self, size, align);
        }
    } else {
        int tailAlign = -align;
        if (tailAlign <= 4) {
            ptr = fn_8015B4A4(self, size);
        } else {
            ptr = fn_8015B344(self, size, tailAlign);
        }
    }
    if (ptr == nullptr) {
        fn_80124034(lbl_80297218, size);
        if (self[0x68] == 1 && lbl_802FF54C != 0) {
            ((void (*)(void*, u32, int))lbl_802FF54C)(self, size, align);
        }
    }
    OSUnlockMutex(self + 0x18);
    return ptr;
}

extern "C" u8* fn_8015C538(u8*, u32, u8, u8, u8, u8);
extern u32 lbl_802FF568;
extern u32 lbl_802FF56C;
extern u8* lbl_802FF570;
extern u8* lbl_802FF574;
extern u8* lbl_802FF578;
extern "C" u8* fn_8015B004(u8* p, u32 size, u32 align) {
    size = (size + 3) & ~3;
    u32 mask = align - 1;
    u32 best = -1;
    u32 pad = 0;
    u8* found = 0;
    for (u8* b = *(u8**)(p + 0x78); b; b = *(u8**)(b + 12)) {
        u32 addr = (u32)(b + 16);
        u32 offset = ((addr + mask) & ~mask) - addr;
        u32 len = *(u32*)(b + 4);
        if (len >= size + offset && best > len) {
            best = len;
            found = b;
            pad = offset;
            if (p[0x6c] || len == size) break;
        }
    }
    lbl_802FF568 = best;
    lbl_802FF56C = pad;
    lbl_802FF570 = found;
    if (found) {
        if (pad >= 16) {
            u8* prev = *(u8**)(found + 8);
            u8* next = *(u8**)(found + 12);
            u8* block = fn_8015C538(found, pad - 16, 0, 0, 0, 0);
            u8* rest = block ? fn_8015C538(block, size, p[0x6d], 0, 0, 0) : 0;
            if (rest) fn_8015BBEC(p, found, prev, rest);
            else fn_8015BBEC(p, found, prev, next);
            if (rest) fn_8015BBEC(p, rest, found, next);
            fn_8015BB50((char*)p, (char*)block);
            lbl_802FF574 = rest;
            lbl_802FF578 = block;
            return block + 16;
        }
        if (pad) {
            u8* prev = *(u8**)(found + 8);
            u8* next = *(u8**)(found + 12);
            fn_8015BC38(p, found);
            u32 len = *(u32*)(found + 4);
            found += pad;
            *(u32*)(found + 4) = len - pad;
            u8* rest = fn_8015C538(found, size, p[0x6d], pad, 0, 0);
            if (rest) fn_8015BBEC(p, rest, prev, next);
            fn_8015BB50((char*)p, (char*)found);
            return found + 16;
        }
        u8* prev = *(u8**)(found + 8);
        u8* next = *(u8**)(found + 12);
        u8* rest = fn_8015C538(found, size, p[0x6d], 0, 0, 0);
        fn_8015BC38(p, found);
        if (rest) fn_8015BBEC(p, rest, prev, next);
        fn_8015BB50((char*)p, (char*)found);
        return found + 16;
    }
    return 0;
}

extern "C" u8* fn_8015C538(u8* p, u32 size, u8 a, u8 b, u8 c, u8 d);
extern "C" u8* fn_8015B260(u8* p, u32 size) {
    u32 best = 0xffffffff;
    u8* found;
    u8* node;
    u8* ret;
    size = (size + 3) & ~3;
    found = 0;
    for (node = *(u8**)(p + 0x78); node != 0; node = *(u8**)(node + 0xc)) {
        if (*(u32*)(node + 4) >= size && best > *(u32*)(node + 4)) {
            best = *(u32*)(node + 4);
            found = node;
            if (*(u8*)(p + 0x6c) != 0 || best == size) {
                break;
            }
        }
    }
    if (found != 0) {
        ret = fn_8015C538(found, size, *(u8*)(p + 0x6d), 0, 0, 0);
        if (ret != 0) {
            fn_8015BBEC(p, ret, *(u8**)(found + 8), *(u8**)(found + 0xc));
        } else {
            fn_8015BC38(p, found);
        }
        fn_8015BB50((char*)p, (char*)found);
        return found + 0x10;
    }
    return 0;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" u8* fn_8015B344(u8* p, u32 size, u32 align) {
    u32 end, len, start;
    u8* node;
    u32 left = 0;
    u8* found = 0;
    u8* ret = 0;
    u32 used;
    for (node = *(u8**)(p + 0x7c); node; node = *(u8**)(node + 8)) {
        len = *(u32*)(node + 4);
        end = (u32)node + len;
        end += 0x10;
        start = (end - size) & ~(align - 1);
        used = end - start;
        if (len >= used) {
            found = node;
            left = len - used;
            ret = (u8*)(start - 0x10);
            break;
        }
    }
    if (found) {
        if (left >= 0x10) {
            fn_8015C518(ret, 0, 0, used, p[0x6d], 0x80);
            *(u32*)(found + 4) = *(u32*)(found + 4) - used - 0x10;
            fn_8015BB50((char*)p, (char*)ret);
            return ret + 0x10;
        } else if (left) {
            fn_8015BC38(p, found);
            fn_8015C518(ret, 0, 0, used, p[0x6d], (u8)(left | 0x80));
            fn_8015BB50((char*)p, (char*)ret);
            return ret + 0x10;
        } else {
            fn_8015BC38(p, found);
            fn_8015C518(ret, 0, 0, used, p[0x6d], 0x80);
            fn_8015BB50((char*)p, (char*)ret);
            return ret + 0x10;
        }
    }
    return 0;
}
#pragma pop

extern "C" u8* fn_8015B4A4(u8* p, u32 size) {
    u8* node;
    u8* found = 0;
    u8* ret;
    u8* prev;
    u8* result;
    u32 aligned = (size + 3) & ~3;
    for (node = *(u8**)(p + 0x7c); node != 0; node = *(u8**)(node + 8)) {
        if (*(u32*)(node + 4) >= aligned) {
            found = node;
            break;
        }
    }
    if (found != 0) {
        ret = fn_8015C57C(found, aligned, 0, 0, *(u8*)(p + 0x6d), 0);
        if (ret != 0) {
            prev = found;
        } else {
            fn_8015BC38(p, found);
            ret = found;
            prev = 0;
        }
        if (prev != 0) {
            fn_8015BBEC(p, prev, *(u8**)(found + 8), *(u8**)(found + 0xc));
        }
        fn_8015BB50((char*)p, (char*)ret);
        result = ret + 0x10;
    } else {
        result = 0;
    }
    return result;
}

extern "C" void* fn_8015C634(u32);
extern "C" int fn_8015C5D4(void*, void*);
extern "C" void fn_8015BC6C(void*, void*);
extern "C" void fn_8015B584(char* p, u32 addr) {
    void* blk;
    fn_801BE3A0(p + 0x18);
    if (*(u32*)(p + 0x30) <= addr && addr <= *(u32*)(p + 0x34) && (blk = fn_8015C634(addr)) != 0) {
        fn_8015C5D4(blk, p);
    }
    fn_801BE47C(p + 0x18);
}

#pragma push
#pragma dont_inline on
extern "C" void fn_8015B5F8(char* p) {
    fn_801BE3A0(p + 0x18);
    fn_80159CE0(p);
    *(int*)(p + 0x78) = *(int*)(p + 0x30);
    *(int*)(p + 0x7c) = *(int*)(p + 0x78);
    fn_8015C518(*(char**)(p + 0x78), 0, 0, *(int*)(p + 0x38) - 0x10, 0, 0);
    *(int*)(p + 0x80) = 0;
    *(int*)(p + 0x84) = 0;
    fn_801BE47C(p + 0x18);
}

#pragma push
#pragma dont_inline on
extern "C" void fn_8015B674(char* p) {
    char* n;
    char* next;
    fn_801BE3A0(p + 0x18);
    n = *(char**)(p + 0x80);
    while (n != 0) {
        if (*(unsigned char*)(n + 2) & 0x80) {
            fn_8015A3E4(p, (unsigned long)(n + 0x10), *(unsigned long*)(n + 4));
            next = *(char**)(n + 0xc);
            fn_8015C5D4(n, p);
            n = next;
        } else {
            n = *(char**)(n + 0xc);
        }
    }
    fn_801BE47C(p + 0x18);
}

extern "C" void fn_8015B704(void) {}

extern "C" char fn_8015B708(char* p, char v) {
    char old;
    fn_801BE3A0(p + 0x18);
    old = *(char*)(p + 0x6d);
    *(char*)(p + 0x6d) = v;
    fn_801BE47C(p + 0x18);
    return old;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" s32 fn_8015B760(u8* heap, u32 addr, u32 size) {
    OSLockMutex(heap + 0x18);
    u8* block = (u8*)fn_8015C634(addr);
    if (!block || addr < *(u32*)(heap + 0x30) || *(u32*)(heap + 0x34) < addr) {
        OSUnlockMutex(heap + 0x18);
        return -1;
    }
    size = (size + 3) & ~3;
    if (size == *(u32*)(block + 4)) {
        OSUnlockMutex(heap + 0x18);
        return size;
    }
    if (size > *(u32*)(block + 4)) {
        u8* end = *(u32*)(block + 4) + (block + 16);
        u8* found = 0;
        for (u8* p = *(u8**)(heap + 0x78); p; p = *(u8**)(p + 12)) {
            if (p == end) {
                found = p;
                break;
            }
        }
        if (!found) {
            OSUnlockMutex(heap + 0x18);
            return -1;
        }
        if (size > 16 + *(u32*)(block + 4) + *(u32*)(found + 4)) {
            OSUnlockMutex(heap + 0x18);
            return -1;
        }
        fn_8015BC38(heap, found);
        *(u32*)(block + 4) += *(u32*)(found + 4) + 16;
        if (*(u32*)(block + 4) - size > 16) {
            u8* rest = fn_8015C538(block, size, block[3], block[2], 0, 0);
            if (rest) fn_8015BC6C(heap, rest);
        }
    } else if (*(u32*)(block + 4) - size > 16) {
        u8* rest = fn_8015C538(block, size, block[3], block[2], 0, 0);
        if (rest) fn_8015BC6C(heap, rest);
    }
    OSUnlockMutex(heap + 0x18);
    return *(u32*)(block + 4);
}
#pragma pop

extern "C" long fn_8015B91C(char* p, unsigned long addr) {
    char* n;
    fn_801BE3A0(p + 0x18);
    n = (char*)fn_8015C634(addr);
    if (n == 0 || addr < *(unsigned long*)(p + 0x30) || *(unsigned long*)(p + 0x34) < addr) {
        fn_801BE47C(p + 0x18);
        return -1;
    }
    fn_801BE47C(p + 0x18);
    return *(long*)(n + 4);
}

extern "C" long fn_8015B9A4(char* p) {
    char* n;
    long max;
    fn_801BE3A0(p + 0x18);
    max = 0;
    for (n = *(char**)(p + 0x78); n != 0; n = *(char**)(n + 0xc)) {
        if (max < *(long*)(n + 4)) {
            max = *(long*)(n + 4);
        }
    }
    fn_801BE47C(p + 0x18);
    return max;
}

extern "C" char* fn_8015BA10(char* p) {
    long max;
    char* best;
    char* n;
    fn_801BE3A0(p + 0x18);
    max = 0;
    best = 0;
    for (n = *(char**)(p + 0x78); n != 0; n = *(char**)(n + 0xc)) {
        if (max < *(long*)(n + 4)) {
            max = *(long*)(n + 4);
            best = n;
        }
    }
    fn_801BE47C(p + 0x18);
    return best;
}

extern "C" long fn_8015BA84(char* p) {
    char* n;
    long sum = 0;
    fn_801BE3A0(p + 0x18);
    for (n = *(char**)(p + 0x78); n != 0; n = *(char**)(n + 0xc)) {
        sum += *(long*)(n + 4);
    }
    fn_801BE47C(p + 0x18);
    return sum;
}

extern "C" long fn_8015BAE8(char* p) {
    char* n;
    long sum;
    fn_801BE3A0(p + 0x18);
    sum = 0;
    for (n = *(char**)(p + 0x80); n != 0; n = *(char**)(n + 0xc)) {
        sum += *(long*)(n + 4) + 0x10;
    }
    fn_801BE47C(p + 0x18);
    return sum;
}

extern "C" void fn_8015BB50(char* p, char* q) {
    char* tail;
    if (q == 0) {
        fn_8011C9EC(lbl_80297240, 0x620, &lbl_802FE168, lbl_80297250);
    }
    tail = *(char**)(p + 0x84);
    *(u16*)q = 0x484d;
    if (tail != 0) {
        *(char**)(tail + 0xc) = q;
        *(char**)(q + 8) = tail;
    } else {
        *(char**)(q + 8) = 0;
    }
    *(char**)(p + 0x84) = q;
    if (*(char**)(p + 0x80) == 0) {
        *(char**)(p + 0x80) = q;
    }
    *(char**)(q + 0xc) = 0;
}

extern "C" void fn_8015BBEC(u8* list, u8* node, u8* prev, u8* next) {
    if (prev == 0) {
        *(u8**)(list + 0x78) = node;
        *(u8**)(node + 0x8) = 0;
    } else {
        *(u8**)(prev + 0xc) = node;
        *(u8**)(node + 0x8) = prev;
    }
    if (next == 0) {
        *(u8**)(list + 0x7c) = node;
        *(u8**)(node + 0xc) = 0;
    } else {
        *(u8**)(next + 0x8) = node;
        *(u8**)(node + 0xc) = next;
    }
    *(u16*)node = 0;
}

extern "C" void fn_8015BC38(u8* list, u8* node) {
    u8* prev = *(u8**)(node + 0x8);
    u8* next = *(u8**)(node + 0xc);
    if (prev == 0) {
        *(u8**)(list + 0x78) = next;
    } else {
        *(u8**)(prev + 0xc) = next;
    }
    if (next == 0) {
        *(u8**)(list + 0x7c) = prev;
        return;
    }
    *(u8**)(next + 0x8) = prev;
}

extern "C" void fn_8015BE50(u8* list, u8* block);
#pragma use_lmw_stmw off
extern "C" void fn_8015BC6C(void* heap, void* ptr) {
    u8* list = (u8*)heap;
    u8* block = (u8*)ptr;
    u8* original = (u8*)ptr;
    u8* first;
    u32 size = *(u32*)(original + 4);
    *(u16*)original = 0;
    u8* end = original + size;
    u32 offset = original[2] & 0x7f;
    if (offset) {
        block = original - offset;
        size += offset;
        block[3] = 0;
        end = block + size;
        block[2] = 0;
        *(u32*)(block + 4) = size;
    }
    first = *(u8**)(list + 0x78);
    if (!first) {
        fn_8015C518(block, 0, 0, size, 0, 0);
        *(u8**)(list + 0x78) = block;
        *(u8**)(list + 0x7c) = block;
        *(u8**)(list + 0x78) = block;
        *(u8**)(block + 8) = NULL;
        *(u8**)(list + 0x7c) = block;
        *(u8**)(block + 12) = NULL;
        *(u16*)block = 0;
        return;
    }
    if (first >= end) {
        fn_8015C518(block, 0, 0, size, 0, 0);
        u8* next = *(u8**)(list + 0x78);
        *(u8**)(list + 0x78) = block;
        *(u8**)(block + 8) = NULL;
        if (!next) {
            *(u8**)(list + 0x7c) = block;
            *(u8**)(block + 12) = NULL;
        } else {
            *(u8**)(next + 8) = block;
            *(u8**)(block + 12) = next;
        }
        *(u16*)block = 0;
        fn_8015BE50(list, block);
        return;
    }
    if (*(u8**)(list + 0x7c) <= block) {
        fn_8015C518(block, 0, 0, size, 0, 0);
        u8* prev = *(u8**)(list + 0x7c);
        if (!prev) {
            *(u8**)(list + 0x78) = block;
            *(u8**)(block + 8) = NULL;
        } else {
            *(u8**)(prev + 12) = block;
            *(u8**)(block + 8) = prev;
        }
        *(u8**)(list + 0x7c) = block;
        *(u8**)(block + 12) = NULL;
        *(u16*)block = 0;
        fn_8015BE50(list, *(u8**)(block + 8));
        return;
    }
    for (u8* node = first; node; node = *(u8**)(node + 12)) {
        if (node < block && block < *(u8**)(node + 12)) {
            *(u8**)(block + 12) = *(u8**)(node + 12);
            *(u8**)(block + 8) = node;
            *(u8**)(node + 12) = block;
            *(u8**)(*(u8**)(block + 12) + 8) = block;
            block[3] = 0;
            fn_8015BE50(list, block);
            fn_8015BE50(list, node);
            return;
        }
    }
}
#pragma use_lmw_stmw reset

extern char lbl_80297218[];
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8015BE50(u8* list, u8* block) {
    u8* node = block;
    char* str = lbl_80297218;
    u8* end = node + *(u32*)(block + 4);
    u8* next = *(u8**)(block + 0xc);
    u8* start = next - (next[2] & 0x7f);
    end = (u8*)((u32)end + 0x10);
    if (end > start) {
        fn_80124034(str + 0x4c);
        ((VObj_8003B920*)JKRHeap_sCurrentHeap)->m5();
        fn_8011C9EC(str + 0x28, 0x71c, &lbl_802FE168, str + 0x70);
    }
    if (end == start) {
        u32 size = *(u32*)(next + 4) + (next[2] & 0x7f);
        *(u32*)(node + 4) = size + *(u32*)(node + 4) + 0x10;
        u8* prev = *(u8**)(node + 8);
        u8* after = *(u8**)(next + 0xc);
        if (prev == 0) {
            *(u8**)(list + 0x78) = node;
            *(u8**)(node + 0x8) = 0;
        } else {
            *(u8**)(prev + 0xc) = node;
            *(u8**)(node + 0x8) = prev;
        }
        if (after == 0) {
            *(u8**)(list + 0x7c) = node;
            *(u8**)(node + 0xc) = 0;
        } else {
            *(u8**)(after + 0x8) = node;
            *(u8**)(node + 0xc) = after;
        }
        *(u16*)node = 0;
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80124110(char* message);
#pragma push
#pragma use_lmw_stmw off
extern "C" bool fn_8015BF60(u8* heap) {
    char* str = lbl_80297218;
    OSLockMutex(heap + 0x18);
    u32 total = 0;
    bool ok = true;
    for (u8* p = *(u8**)(heap + 0x80); p; p = *(u8**)(p + 12)) {
        u16 magic = *(u16*)p;
        if (magic != 0x484D) {
            u8 lo = magic;
            u8 hi = magic >> 8;
            ok = false;
            fn_80124034(str + 0x7C, p, hi, lo);
        }
        u8* next = *(u8**)(p + 12);
        if (next) {
            if (*(u16*)next != 0x484D) {
                ok = false;
                fn_80124034(str + 0xA8, p, next);
                break;
            }
            if (*(u8**)(next + 8) != p) {
                ok = false;
                fn_80124034(str + 0xD8, next, *(u8**)(next + 8));
            }
        } else if (*(u8**)(heap + 0x84) != p) {
            ok = false;
            fn_80124034(str + 0x104, p, *(u8**)(heap + 0x84));
        }
        total += *(u32*)(p + 4) + (p[2] & 0x7F);
        total += 16;
    }
    for (u8* p = *(u8**)(heap + 0x78); p; p = *(u8**)(p + 12)) {
        total += *(u32*)(p + 4) + 16;
        u8* next = *(u8**)(p + 12);
        if (next) {
            if (*(u8**)(next + 8) != p) {
                ok = false;
                fn_80124034(str + 0xD8, next, *(u8**)(next + 8));
            }
            if (p + 16 + *(u32*)(p + 4) > *(u8**)(p + 12)) {
                ok = false;
                fn_80124034(str + 0x130, p, *(u32*)(p + 4));
            }
        } else if (*(u8**)(heap + 0x7C) != p) {
            ok = false;
            fn_80124034(str + 0x104, p, *(u8**)(heap + 0x7C));
        }
    }
    if (total != *(u32*)(heap + 0x38)) {
        ok = false;
        fn_80124034(str + 0x158, *(u32*)(heap + 0x38), total);
    }
    if (!ok) fn_80124110(str + 0x188);
    OSUnlockMutex(heap + 0x18);
    return ok;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" bool fn_8015C148(NaviJKRExpHeap* self) {
    NaviJKRExpHeapStrings* strs = (NaviJKRExpHeapStrings*)lbl_80297218;
    OSLockMutex(self->mutex);
    bool result = self->check();
    u32 usedBytes = 0;
    u32 usedCount = 0;
    u32 freeCount = 0;
    fn_80123F9C(strs->dumpHeader);
    fn_80123F9C(strs->usedBlocks);
    if (self->usedHead == NULL) {
        fn_80123F9C(&lbl_802FE16C);
    }
    for (NaviJKRExpHeapBlock* block = self->usedHead; block; block = block->next) {
        if (block->magic != 0x484d) {
            fn_80123EC0(strs->invalidBlock, block);
            break;
        }
        int alignment = block->flags & 0x7f;
        void* content = block + 1;
        const char* type = (block->flags & 0x80) ? &lbl_802FE174 : &lbl_802FE17C;
        fn_80123EC0(strs->block, type, content, block->size, block->groupId, alignment, block->prev, block->next);
        usedBytes += sizeof(NaviJKRExpHeapBlock) + block->size + (block->flags & 0x7f);
        usedCount++;
    }
    fn_80123F9C(strs->freeBlocks);
    if (self->freeHead == NULL) {
        fn_80123F9C(&lbl_802FE16C);
    }
    for (NaviJKRExpHeapBlock* block = self->freeHead; block; block = block->next) {
        fn_80123EC0(strs->block, &lbl_802FE184, block + 1, block->size, block->groupId, block->flags & 0x7f, block->prev, block->next);
        freeCount++;
    }
    fn_80123EC0(strs->total, usedBytes, self->heapSize, 100.0f * ((f32)usedBytes / (f32)self->heapSize), usedCount, freeCount);
    OSUnlockMutex(self->mutex);
    return result;
}

#pragma push
#pragma use_lmw_stmw off
#pragma dont_inline off
extern "C" bool fn_8015C318(NaviJKRExpHeap* self) {
    NaviJKRExpHeapStrings* strs = (NaviJKRExpHeapStrings*)lbl_80297218;
    OSLockMutex(self->mutex);
    bool result = self->check();
    u32 usedBytes = 0;
    u32 usedCount = 0;
    u32 freeCount = 0;
    fn_80123F9C(strs->dumpHeader);
    fn_80123F9C(strs->usedBlocks);
    if (self->usedHead == NULL) {
        fn_80123F9C(&lbl_802FE16C);
    } else {
        NaviJKRExpHeapBlock* last = NULL;
        while (true) {
            NaviJKRExpHeapBlock* block = (NaviJKRExpHeapBlock*)0xffffffff;
            for (NaviJKRExpHeapBlock* iter = self->usedHead; iter; iter = iter->next) {
                if (last < iter && iter < block) {
                    block = iter;
                }
            }
            if (block == (NaviJKRExpHeapBlock*)0xffffffff) {
                break;
            }
            if (block->magic != 0x484d) {
                fn_80123EC0(strs->invalidBlock);
                break;
            }
            int alignment = block->flags & 0x7f;
            void* content = block + 1;
            const char* type = (block->flags & 0x80) ? &lbl_802FE174 : &lbl_802FE17C;
            fn_80123EC0(strs->block, type, content, block->size, block->groupId, alignment, block->prev, block->next);
            usedBytes += sizeof(NaviJKRExpHeapBlock) + block->size + (block->flags & 0x7f);
            usedCount++;
            last = block;
        }
    }
    fn_80123F9C(strs->freeBlocks);
    if (self->freeHead == NULL) {
        fn_80123F9C(&lbl_802FE16C);
    }
    for (NaviJKRExpHeapBlock* block = self->freeHead; block; block = block->next) {
        fn_80123EC0(strs->block, &lbl_802FE184, block + 1, block->size, block->groupId, block->flags & 0x7f, block->prev, block->next);
        freeCount++;
    }
    fn_80123EC0(strs->total, usedBytes, self->heapSize, 100.0f * ((f32)usedBytes / (f32)self->heapSize), usedCount, freeCount);
    OSUnlockMutex(self->mutex);
    return result;
}
#pragma pop

#pragma pop

#pragma pop

#pragma pop
extern "C" void fn_8015C518(void* p, int a, int b, int c, int d, int e) {
    *(u16*)p = 0x484d;
    ((u8*)p)[2] = e;
    ((u8*)p)[3] = d;
    *(u32*)((u8*)p + 0x4) = c;
    *(u32*)((u8*)p + 0x8) = a;
    *(u32*)((u8*)p + 0xc) = b;
}

extern "C" u8* fn_8015C538(u8* p, u32 size, u8 a, u8 b, u8 c, u8 d) {
    u8* n = 0;
    p[3] = a;
    p[2] = b;
    if (*(u32*)(p + 4) >= size + 0x10) {
        n = (u8*)(size + (u32)p);
        n[0x13] = c;
        n[0x12] = d;
        *(u32*)(n + 0x14) = *(u32*)(p + 4) - (size + 0x10);
        n += 0x10;
        *(u32*)(p + 4) = size;
    }
    return n;
}

extern "C" u8* fn_8015C57C(u8* p, u32 size, u8 a, u8 b, u8 c, u8 flags) {
    u8* n = 0;
    if (*(u32*)(p + 4) >= size + 0x10) {
        n = p + *(u32*)(p + 4) - size;
        n[3] = c;
        n[2] = flags | 0x80;
        *(u32*)(n + 4) = size;
        p[3] = a;
        p[2] = b;
        *(u32*)(p + 4) -= size + 0x10;
    } else {
        p[3] = c;
        p[2] = 0x80;
    }
    return n;
}

extern "C" int fn_8015C5D4(void* node, void* list) {
    u8* next = *(u8**)((u8*)node + 0xc);
    u8* prev = *(u8**)((u8*)node + 0x8);
    if (prev == 0) {
        *(u8**)((u8*)list + 0x80) = next;
    } else {
        *(u8**)(prev + 0xc) = next;
    }
    if (next == 0) {
        *(u8**)((u8*)list + 0x84) = prev;
    } else {
        *(u8**)(next + 0x8) = prev;
    }
    fn_8015BC6C(list, node);
    return 0;
}

extern "C" void* fn_8015C634(u32 addr) {
    if (addr != 0) {
        u16* n = (u16*)(addr - 0x10);
        if (*n == 0x484d) {
            return n;
        }
    }
    return 0;
}

extern "C" void fn_8015C650(u8* p, u32* out, u32 id) {
    u8* e;
    u32 total;
    out[5] = id;
    if (id <= 0xff) {
        fn_801BE3A0(p + 0x18);
        total = 0;
        for (e = *(u8**)(p + 0x80); e != 0; e = *(u8**)(e + 0xc)) {
            if (e[3] == (u8)id) {
                total += *(u32*)(e + 4) + 0x10;
            }
        }
        fn_801BE47C(p + 0x18);
        out[0] = total;
    } else {
        out[0] = *(u32*)(p + 0x38) - fn_80159DE0(p);
    }
    total = 0;
    for (e = *(u8**)(p + 0x80); e != 0; e = *(u8**)(e + 0xc)) {
        if (id <= 0xff) {
            if (e[3] == id) {
                total += (u32)e * 3;
            }
        } else {
            total += (u32)e * 3;
        }
    }
    out[1] = total;
}

#pragma pop

#pragma pop
extern "C" BOOL fn_8015C744(void* p, u32* a, u32* b) {
    BOOL r = 1;
    if (a[1] != b[1]) {
        r = 0;
    }
    if (a[0] == b[0]) {
        return r;
    }
    return 0;
}

extern "C" s32 fn_8015C774(void) {
    return 0x45585048;
}

extern "C" u8 fn_8015C780(u8* p) {
    return p[0x6d];
}

extern "C" void* fn_8015C788(u32 size, void* heap, void* arg) {
    void* p;
    void* q;
    if (heap == NULL) {
        heap = lbl_802FF548;
    }
    if (size == 0xffffffff) {
        size = fn_80159E0C(heap, 0x10);
    }
    size &= ~0xf;
    if (size < 0x80) {
        return NULL;
    }
    p = fn_80159BE0(size, 0x10, heap);
    q = (u8*)p + 0x80;
    if (p == NULL) {
        return NULL;
    }
    return fn_8015C89C(p, q, size - 0x80, heap, arg);
}

extern "C" void fn_8015C83C(Unk8015AD64* p) {
    u32 iVar = *(u32*)(*(u32*)((u8*)p + 0x50) + 0xc);
    if (iVar != 0) {
        p->vf08(-1);
        JKRHeap_free(p, iVar);
    }
}

extern "C" void fn_80166FC4(void* a, void* b);
extern "C" void fn_80166B70(void* a, u32 b);
extern "C" void* fn_8015C89C(void* p, void* param_2, u32 param_3, void* param_4, void* param_5) {
    fn_801598A4(p, param_2, param_3, param_4, (u32)param_5);
    *(void**)p = lbl_802977D0;
    *(u32*)((u8*)p + 0x6c) = *(u32*)((u8*)p + 0x38);
    *(u32*)((u8*)p + 0x70) = *(u32*)((u8*)p + 0x30);
    *(u32*)((u8*)p + 0x74) = *(u32*)((u8*)p + 0x34);
    *(u32*)((u8*)p + 0x78) = 0;
    return p;
}

extern void* lbl_802977D0[];
extern "C" void* fn_8015C8F8(void* p, s16 param_2) {
    if (p != nullptr) {
        *(void**)p = lbl_802977D0;
        fn_8015A530(p);
        fn_801599D0(p, 0);
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" int fn_8015C960(void* p) {
    u8* h;
    u32 size;
    u32 aligned;
    u8* self = (u8*)p;
    h = *(u8**)(*(u8**)(self + 0x50) + 0xc);
    if (h != nullptr) {
        fn_801BE3A0(self + 0x18);
        u32 end = *(u32*)(self + 0x30);
        size = end - (u32)self;
        aligned = (*(u32*)(self + 0x70) - end + 0x1f) & ~0x1f;
        size += aligned;
        if (fn_80159D5C(h, self, size) != -1) {
            *(u32*)(self + 0x6c) = 0;
            *(u32*)(self + 0x38) = aligned;
            *(u32*)(self + 0x34) = *(u32*)(self + 0x30) + *(u32*)(self + 0x38);
            *(u32*)(self + 0x70) = *(u32*)(self + 0x34);
            *(u32*)(self + 0x74) = *(u32*)(self + 0x34);
        }
        fn_801BE47C(self + 0x18);
        return size;
    }
    return -1;
}

extern "C" int fn_8015CA24(char* param_1, u32 param_2, s32 param_3) {
    int r;
    fn_801BE3A0(param_1 + 0x18);
    if (param_2 < 4) {
        param_2 = 4;
    }
    if (param_3 >= 0) {
        r = fn_8015CAD4(param_1, param_2, param_3 >= 4 ? param_3 : 4);
    } else {
        s32 n = 4;
        if (-param_3 >= 4) {
            n = -param_3;
        }
        r = fn_8015CBAC(param_1, param_2, n);
    }
    fn_801BE47C(param_1 + 0x18);
    return r;
}

extern char lbl_80297628[];
extern "C" int fn_8015CAD4(void* p, u32 size, s32 align) {
    u8* self = (u8*)p;
    int ret = 0;
    u32 n = (size + 3) & ~3;
    u32 cur = *(u32*)(self + 0x70);
    u32 aligned = ~(align - 1) & (align + cur - 1);
    u32 need = n + (aligned - cur);
    if (need <= *(u32*)(self + 0x6c)) {
        *(u32*)(self + 0x70) = cur + need;
        *(u32*)(self + 0x6c) -= need;
        ret = aligned;
    } else {
        fn_80124034(lbl_80297628);
        if (self[0x68] == 1 && lbl_802FF54C != 0) {
            ((void (*)(void*, u32, s32))lbl_802FF54C)(p, n, align);
        }
    }
    return ret;
}

extern "C" int fn_8015CBAC(void* p, u32 r4, s32 r5) {
    s32 iVar6 = r5;
    u32 uVar5 = 0;
    u32 uVar2 = (r4 + 3) & ~3;
    u32 iVar1 = *(u32*)((u8*)p + 0x74);
    u32 uVar3 = ~(iVar6 - 1) & iVar1 - uVar2;
    u32 uVar4 = iVar1 - uVar3;
    if (uVar4 <= *(u32*)((u8*)p + 0x6c)) {
        *(u32*)((u8*)p + 0x74) = iVar1 - uVar4;
        *(u32*)((u8*)p + 0x6c) = *(u32*)((u8*)p + 0x6c) - uVar4;
        uVar5 = uVar3;
    } else {
        fn_80124034(lbl_8029765C);
        if (*((u8*)p + 0x68) == 1 && lbl_802FF54C != 0) {
            ((void (*)(void*, u32, s32))lbl_802FF54C)(p, uVar2, iVar6);
        }
    }
    return uVar5;
}

extern "C" void fn_8015CC7C(void) {
    fn_80124034(lbl_80297690);
}

extern "C" void fn_8015CCA8(char* p) {
    fn_801BE3A0(p + 0x18);
    fn_80159CE0(p);
    *(int*)(p + 0x6c) = *(int*)(p + 0x38);
    *(int*)(p + 0x70) = *(int*)(p + 0x30);
    *(int*)(p + 0x74) = *(int*)(p + 0x34);
    *(int*)(p + 0x78) = 0;
    fn_801BE47C(p + 0x18);
}

extern "C" void fn_8015CD08(unsigned char* p) {
    unsigned char* q;
    unsigned int a;
    unsigned int b;
    fn_801BE3A0(p + 0x18);
    a = *(unsigned int*)(p + 0x34);
    b = *(unsigned int*)(p + 0x74);
    if (b != a) {
        fn_8015A48C(p);
    }
    *(unsigned int*)(p + 0x6c) += *(unsigned int*)(p + 0x34) - *(unsigned int*)(p + 0x74);
    *(unsigned int*)(p + 0x74) = *(unsigned int*)(p + 0x34);
    for (q = *(unsigned char**)(p + 0x78); q != 0; q = *(unsigned char**)(q + 0x10)) {
        *(unsigned int*)(q + 0xc) = *(unsigned int*)(p + 0x34);
    }
    fn_801BE47C(p + 0x18);
}

extern "C" void fn_8015CD94(void) {
}

extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BE47C(void*);
extern "C" void fn_8015A48C(void*);
extern "C" void fn_80124034(const char* fmt, ...);
extern char lbl_802976B8[];
extern char lbl_80297718[];
extern "C" int fn_8015CD98(void) {
    fn_80124034(lbl_802976B8);
    return -1;
}

extern char lbl_802976E8[];
extern "C" int fn_8015CDC8(void) {
    fn_80124034(lbl_802976E8);
    return -1;
}

extern "C" int fn_8015CDF8(unsigned char* p) {
    int result;
    fn_801BE3A0(p + 0x18);
    result = 1;
    if (*(unsigned int*)(p + 0x6c) + (*(unsigned int*)(p + 0x70) - *(unsigned int*)(p + 0x30)) + (*(unsigned int*)(p + 0x34) - *(unsigned int*)(p + 0x74)) != *(unsigned int*)(p + 0x38)) {
        result = 0;
        fn_80124034(lbl_80297718);
    }
    fn_801BE47C(p + 0x18);
    return result;
}

extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
extern "C" void fn_80123EC0(const char*, ...);
#pragma push
#pragma use_lmw_stmw off
extern "C" bool fn_8015CE84(void* self) {
    struct Strs {
        u8 pad[0x124];
        char s1[0x14];
        char s2[0x14];
        char s3[0x14];
    };
    struct SolidHeap {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual bool check();
        u8 pad04[0x14];
        u8 mMutex[0x18];
        u32 mStart;
        u32 mEnd;
        u32 mSize;
        u8 pad3c[0x34];
        u32 mSolidHead;
        u32 mSolidTail;
    };
    Strs* strs = (Strs*)lbl_80297628;
    SolidHeap* heap = (SolidHeap*)self;
    bool result = heap->check();
    OSLockMutex(heap->mMutex);
    s32 total = (heap->mSolidHead - heap->mStart) + (heap->mEnd - heap->mSolidTail);
    fn_80123EC0(strs->s1, heap->mStart, heap->mSolidHead - heap->mStart);
    fn_80123EC0(strs->s2, heap->mSolidTail, heap->mEnd - heap->mSolidTail);
    fn_80123EC0(strs->s3, total, heap->mSize, 100.0f * ((f32)total / (f32)heap->mSize));
    OSUnlockMutex(heap->mMutex);
    return result;
}
#pragma pop

extern "C" void fn_8015CF88(void* p, u32* r4, u32 r5) {
    r4[5] = r5;
    u32 n = fn_80159DE0(p);
    r4[0] = *(u32*)((u8*)p + 0x38) - n;
    u32 t = *(u32*)((u8*)p + 0x70);
    t += *(u32*)((u8*)p + 0x74) * 3;
    r4[1] = t;
}

extern "C" BOOL fn_8015CFE4(void* p, u32* a, u32* b) {
    BOOL r = 1;
    if (a[1] != b[1]) {
        r = 0;
    }
    if (a[0] == b[0]) {
        return r;
    }
    return 0;
}

extern "C" u32 fn_8015D014(void)
{
    return 0x534C4944;
}

extern "C" u32 fn_8015D020(u8* p) {
    return *(u32*)(p + 0x6c);
}

extern "C" u32 fn_8015D028(u8* p) {
    return *(u32*)(p + 0x70);
}

extern "C" void fn_8015D030(void) {
    fn_80159DB4();
}

extern "C" void* JKRDisposer_construct(void* p) {
    *(void**)p = lbl_8029783C;
    u8* obj = (u8*)p;
    fn_80166B58(obj + 0x8, obj);
    *(u32*)((u8*)p + 0x4) = (u32)JKRHeap_findFromRoot(p);
    if (*(u32*)((u8*)p + 0x4) != 0) {
        JSUPtrList_append(*(u8**)((u8*)p + 0x4) + 0x5c, (void*)((u32)p + 0x8));
    }
    return p;
}

extern "C" void* fn_8015D0B8(void* p, s16 param_2) {
    if (p != nullptr) {
        *(void**)p = lbl_8029783C;
        if (*(void**)((u8*)p + 0x4) != 0) {
            fn_80166FC4(*(u8**)((u8*)p + 0x4) + 0x5c, (u8*)p + 0x8);
        }
        if ((s32)p + 0x8 != 0) {
            fn_80166B70((u8*)p + 0x8, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void* JKRThread_construct(void* p, u32 a2, u32 a3, u32 a4) {
    u32 ret;
    JKRDisposer_construct(p);
    *(void**)p = lbl_802979B8;
    fn_80166B58((u8*)p + 0x18, p);
    *(u32*)((u8*)p + 0x68) = 0;
    *(u32*)((u8*)p + 0x64) = 0;
    *(u32*)((u8*)p + 0x6c) = 0;
    *(u8*)((u8*)p + 0x60) = 0;
    *(u32*)((u8*)p + 0x70) = 0;
    ret = (u32)JKRHeap_findFromRoot(p);
    if (ret == 0) {
        ret = JKRHeap_sSystemHeap;
    }
    fn_8015D3E4(p, ret, a2, a4);
    fn_8015D374((u8*)p, *(void**)((u8*)p + 0x28), a3);
    return p;
}

extern "C" void* fn_8015D1F4(void* p, u8* a2, u32 a3) {
    JKRDisposer_construct(p);
    *(void**)p = lbl_802979B8;
    fn_80166B58((u8*)p + 0x18, p);
    *(u32*)((u8*)p + 0x68) = 0;
    *(u32*)((u8*)p + 0x64) = 0;
    *(u32*)((u8*)p + 0x6c) = 0;
    *(u8*)((u8*)p + 0x60) = 0;
    *(u32*)((u8*)p + 0x70) = 0;
    *(u32*)((u8*)p + 0x28) = 0;
    *(u8**)((u8*)p + 0x2c) = a2;
    *(u32*)((u8*)p + 0x5c) = *(u32*)(a2 + 0x308) - *(u32*)(a2 + 0x304);
    *(u32*)((u8*)p + 0x58) = *(u32*)(a2 + 0x304);
    fn_8015D374((u8*)p, (void*)JKRHeap_sSystemHeap, a3);
    return p;
}

extern "C" void* fn_8015D29C(void* p, s16 param_2) {
    if (p != 0) {
        *(void**)p = lbl_802979B8;
        fn_80166FC4(lbl_802EE20C, (void*)((u32)p + 0x18));
        if (*(u32*)((u8*)p + 0x28) != 0) {
            if (fn_801C0288(*(void**)((u8*)p + 0x2c)) == 0) {
                fn_801C0E4C(*(void**)((u8*)p + 0x2c));
                OSCancelThread(*(void**)((u8*)p + 0x2c));
            }
            JKRHeap_free(*(void**)((u8*)p + 0x58), *(s32*)((u8*)p + 0x28));
            JKRHeap_free(*(void**)((u8*)p + 0x2c), *(s32*)((u8*)p + 0x28));
        }
        JKRHeap_free(*(void**)((u8*)p + 0x50), 0);
        if ((s32)p + 0x18 != 0) {
            fn_80166B70((u8*)p + 0x18, 0);
        }
        fn_8015D0B8(p, 0);
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_8015D374(u8* p, void* r4, u32 r5) {
    *(u32*)(p + 0x54) = r5;
    *(void**)(p + 0x50) = fn_80159BE0(*(u32*)(p + 0x54) << 2, 0, r4);
    fn_801BDDBC(p + 0x30, *(void**)(p + 0x50), *(u32*)(p + 0x54));
    JSUPtrList_append(lbl_802EE20C, p + 0x18);
    *(u32*)(p + 0x74) = 0;
    *(u32*)(p + 0x78) = 0;
}

extern "C" void fn_8015D3E4(void* p, u32 a, u32 b, u32 c) {
    *(u32*)((u8*)p + 0x28) = a;
    *(u32*)((u8*)p + 0x5c) = b & ~0x1f;
    *(void**)((u8*)p + 0x58) = fn_80159BE0(*(u32*)((u8*)p + 0x5c), 0x20, *(void**)((u8*)p + 0x28));
    *(void**)((u8*)p + 0x2c) = fn_80159BE0(0x318, 0x20, *(void**)((u8*)p + 0x28));
    fn_801C0884(*(void**)((u8*)p + 0x2c), (void*)fn_8015D474, p, (void*)(*(u32*)((u8*)p + 0x58) + *(u32*)((u8*)p + 0x5c)), *(u32*)((u8*)p + 0x5c), c, 1);
}

extern "C" void fn_8015D474(VObj_80088CF8* obj) {
    obj->m1();
}

extern "C" void fn_801C00A0(void (*fn)(void*, void*));
extern "C" void fn_8015D544(void*, void*);
extern u32 lbl_802FF584;
extern u32 lbl_802FF588;
extern u32 lbl_802FF590;
extern u32 lbl_802FF594;
extern "C" void* fn_8015D4A0(void* heap) {
    u32* p;
    if (heap == 0) {
        heap = (void*)JKRHeap_sCurrentHeap;
    }
    p = (u32*)fn_8015A9A8(0x28, heap, 0);
    if (p != 0) {
        p[0] = (u32)lbl_8029796C;
        p[1] = (u32)heap;
        fn_801C00A0(fn_8015D544);
        p[3] = 0;
        p[4] = 1;
        p[7] = 0;
        p[6] = 0;
        lbl_802FF588 = 0;
        lbl_802FF594 = 0;
        lbl_802FF590 = 0;
        p[8] = 0;
        p[9] = 0;
        *(u8*)(p + 2) = 1;
    }
    lbl_802FF584 = (u32)p;
    return p;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" u32 OSGetTick();
extern "C" void fn_80124110(char*);
extern "C" NaviSubHeapRet fn_8015A674(NaviSubHeapSelf, NaviSubHeapArg);
extern char lbl_80297878[];
extern void (*lbl_802FF598)(void*, void*);
extern void (*lbl_802FF59C)(void*, void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8015D544(void* prev, void* next) {
    if (lbl_802FF598) lbl_802FF598(prev, next);
    u8* thread;
    u8* link;
    u32 heap = 0;
    lbl_802FF588++;
    for (link = *(u8**)lbl_802EE20C; link; link = *(u8**)(link + 12)) {
        thread = *(u8**)link;
        if (*(void**)(thread + 0x2C) == prev) {
            u32 current = JKRHeap_sCurrentHeap;
            if (current == 0) current = JKRHeap_sCurrentHeap;
            *(u32*)(thread + 0x74) = current;
            if (thread[0x60]) *(u32*)(thread + 0x64) += OSGetTick() - *(u32*)(thread + 0x6C);
        }
        if (*(void**)(thread + 0x2C) == next) {
            if (thread[0x60]) {
                *(u32*)(thread + 0x6C) = OSGetTick();
                (*(u32*)(thread + 0x68))++;
            }
            if (((u8*)lbl_802FF584)[8]) {
                u32 saved = *(u32*)(thread + 0x74);
                heap = saved;
                if (!saved) heap = JKRHeap_sCurrentHeap;
                else if (!fn_8015A674((NaviSubHeapSelf)lbl_802FF548, (NaviSubHeapArg)saved)) {
                    switch (*(int*)(thread + 0x78)) {
                    case 0: break;
                    case 1: fn_80124110(lbl_80297878); heap = JKRHeap_sCurrentHeap; break;
                    case 2: heap = JKRHeap_sCurrentHeap; break;
                    case 3: heap = JKRHeap_sSystemHeap; break;
                    }
                }
            }
        }
    }
    if (heap) fn_80159BA4(heap);
    if (lbl_802FF59C) lbl_802FF59C(prev, next);
}
#pragma pop
extern "C" void fn_80122FD0(void*);
extern "C" void fn_8012359C(void*, const char*, ...);
extern "C" void fn_80123628(void*, const char*);
extern "C" int fn_801E41AC(char*, const char*, ...);
extern "C" f32 fn_801E1714(u64);
extern char lbl_80297848[];
extern char lbl_802FE1D8[];
extern const f32 lbl_80301A68;
extern const f32 lbl_80301A6C;
extern char lbl_802FE1D8[3];
#pragma use_lmw_stmw off
extern "C" void fn_8015D6D0(u8* self, u8* names, void* console) {
    char* formats = lbl_80297848;
    u8* link;
    u32 count;
    char* name;
    u8* thread;
    char* header = formats + 0x5c;
    char* divider = formats + 0x80;
    if (console) {
        fn_80122FD0(console);
        fn_8012359C(console, header, lbl_802FF588, *(u32*)(self + 0x1c), *(u32*)(self + 0x10));
        fn_80123628(console, divider);
    }
    for (link = *(u8**)lbl_802EE20C; link; link = *(u8**)(link + 12)) {
        thread = *(u8**)link;
        if (thread[0x60]) {
            char buffer[16];
            name = NULL;
            if (names) {
                for (u8* p = names; *(char**)(p + 4); p += 8) {
                    if (*(s32*)p == *(s32*)(thread + 0x70)) {
                        name = *(char**)(p + 4);
                        break;
                    }
                }
            }
            if (!name) {
                fn_801E41AC(buffer, "%d", *(s32*)(thread + 0x70));
                name = buffer;
            }
            s64 ticks = *(u64*)(self + 0x18);
            count = *(u32*)(thread + 0x68);
            f32 ratio = *(u32*)(thread + 0x64) / fn_801E1714(ticks);
            u32 whole = (u32)(lbl_80301A68 * ratio);
            u32 fraction = (u32)(lbl_80301A6C * ratio) % 10;
            if (console) {
                fn_8012359C(console, formats + 0xa8, name, count, whole, fraction);
            }
        }
    }
}
#pragma use_lmw_stmw reset

#pragma pop

extern char lbl_8029794C[];
extern u8 lbl_802EE224[];
extern "C" void* fn_8015D868(void* p, s16 param_2) {
    if (p != 0) {
        *(void**)p = lbl_8029794C;
        fn_80166FC4(lbl_802EE224, (void*)((u32)p + 0x7c));
        if ((s32)p + 0x7c != 0) {
            fn_80166B70((u8*)p + 0x7c, 0);
        }
        if (p != 0) {
            *(void**)p = lbl_802979B8;
            fn_80166FC4(lbl_802EE20C, (void*)((u32)p + 0x18));
            if (*(u32*)((u8*)p + 0x28) != 0) {
                if (fn_801C0288(*(void**)((u8*)p + 0x2c)) == 0) {
                    fn_801C0E4C(*(void**)((u8*)p + 0x2c));
                    OSCancelThread(*(void**)((u8*)p + 0x2c));
                }
                JKRHeap_free(*(void**)((u8*)p + 0x58), *(s32*)((u8*)p + 0x28));
                JKRHeap_free(*(void**)((u8*)p + 0x2c), *(s32*)((u8*)p + 0x28));
            }
            JKRHeap_free(*(void**)((u8*)p + 0x50), 0);
            if ((s32)p + 0x18 != 0) {
                fn_80166B70((u8*)p + 0x18, 0);
            }
            fn_8015D0B8(p, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_801BDEE4(void* p, void* out, u32 count);
extern "C" void fn_801BDE1C(u32 a, void* b, u32 c);
extern "C" void fn_8015D978(u8* p) {
    u32* ev;
    OSInitFastCast();
    for (;;) {
        fn_801BDEE4(p + 0x30, &ev, 1);
        if (ev[0] != 0) {
            ((void (*)(u32))ev[0])(ev[1]);
            if (*(u32*)(p + 0x94) != 0) {
                fn_801BDE1C(*(u32*)(p + 0x94), (void*)ev[2], 0);
            }
        }
        ev[0] = 0;
    }
}

extern "C" int fn_8015DA14()
{
	return 0;
}

extern "C" void fn_8015DA1C(void* self, int a) {
    struct VObj_8015DA1C {
        virtual void m0(int, int);
    };
    ((VObj_8015DA1C*)self)->m0(a, 0);
}

extern "C" void* fn_8015DA4C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029796C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8015DA94(void)
{
}

extern "C" void* fn_8015DA98(void* p, s16 param_2) {
    if (p != 0) {
        *(void**)p = lbl_802979A4;
        lbl_802FF580 = 0;
        if (p != 0) {
            *(void**)p = lbl_802979B8;
            fn_80166FC4(lbl_802EE20C, (void*)((u32)p + 0x18));
            if (*(u32*)((u8*)p + 0x28) != 0) {
                if (fn_801C0288(*(void**)((u8*)p + 0x2c)) == 0) {
                    fn_801C0E4C(*(void**)((u8*)p + 0x2c));
                    OSCancelThread(*(void**)((u8*)p + 0x2c));
                }
                JKRHeap_free(*(void**)((u8*)p + 0x58), *(s32*)((u8*)p + 0x28));
                JKRHeap_free(*(void**)((u8*)p + 0x2c), *(s32*)((u8*)p + 0x28));
            }
            JKRHeap_free(*(void**)((u8*)p + 0x50), 0);
            if ((s32)p + 0x18 != 0) {
                fn_80166B70((u8*)p + 0x18, 0);
            }
            fn_8015D0B8(p, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_8015DB88(void) {
    while (1) {
    }
}