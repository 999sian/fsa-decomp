

#define GX_WGPIPE_VOLATILE
#include "types.h"
#include "JSystem/J2D/J2DMatBlock.h"
#include "dolphin/gx.h"
#include "JSystem/J2D/J2DPane.h"
#include "JSystem/JGadget/binary.h"
#include "JSystem/J2D/J2DGrafContext.h"
#include "stdarg.h"
#include "JSystem/J2D/J2DPrint.h"
#include "Navi/JSystem/J2DMatBlock.h"
#include "JSystem/J2D/J2DMaterial.h"
#include "JSystem/JUtility/JUTResource.h"
#include "JSystem/J2D/J2DMaterialFactory.h"
#include "JSystem/JSupport/JSUList.h"
#include "JSystem/J2D/J2DTevStage.h"
#include "JSystem/J3D/J3DAnmTevRegKey.h"
#include "JSystem/JUtility/JUTTexture.h"
#include "string.h"
#include "JSystem/JSupport/JSUStream.h"

struct Link_80167A94 {
    Link_80167A94* next;
    Link_80167A94* prev;
};

struct List_80167A94 {
    u32 count;
    Link_80167A94 head;
};

struct Vec4_80177B10 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};
extern void* lbl_802988A8[];
extern "C" void fn_80118BD0(void* p, int b);

struct Vec_80174620 {
    f32 x, y, z;
    Vec_80174620() {}
    Vec_80174620(const Vec_80174620& o) { x = o.x; y = o.y; z = o.z; }
};
struct Rec_80174620 {
    Vec_80174620 a, b;
    u8 g;
};
struct Slot_80174620 {
    u8 active;
    u8 pad[0xb];
    Rec_80174620 recs[10];
    u8 pad2[4];
};
struct Owner_80174620 {
    u8 pad[0xc];
    Slot_80174620* slots;
};
extern const Rec_80174620 lbl_8020225C;

struct RGB8_8017261C { u8 r, g, b; };
struct Vec2_80168C60 { f32 x, y; };

struct TransformInfo_80178C9C {
    f32 sx, sy, sz;
    s16 rx, ry, rz;
    f32 tx, ty, tz;
};

struct AnmTransform_80178C9C {
    virtual void vf0();
    virtual void vf1();
    virtual void getTransform(u16, TransformInfo_80178C9C*) const;
};

struct Pane_80178C9C {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void calcMtx();

    u16 mAnimPaneIndex;
    u8 pad_06[0xB2];
    f32 mAngleX;
    f32 mAngleY;
    f32 mAngleZ;
    u8 pad_C4[8];
    f32 mScaleX;
    f32 mScaleY;
    f32 mOffsetX;
    f32 mOffsetY;
};

struct VObj_80174F08 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual s32 vf10();
    virtual s32 vf11();
    virtual s32 vf12();
    virtual s32 vf13();
};
extern void* lbl_8029839C[];

extern void* lbl_80298390[];


extern "C" void fn_8015AB1C(void* p);
extern "C" void fn_801C5D48(Mtx m);
extern "C" void fn_801D9F18(s32 attr, s32 type);
extern "C" void fn_801DA39C(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);

struct VObj_80178E10 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void vf20(int mode);
};
extern "C" s32 fn_80166A54(void);
extern "C" void fn_801667B4(void* a, u32 b, u32 c, u32 d);
extern "C" void fn_80166970(void* a, u32 b, u32 c, u32 d);
extern "C" void JSUPtrList_append(void*, void*);
extern "C" void fn_80176728(J2DPane* self, J2DPane* parent, bool isVisible, u64 tag, const JGeometry::TBox2f& box);
extern "C" void fn_801768C8(void* self, u32 a, u32 b, u32 c);
struct Rgba4_80166424 {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};
extern "C" u32 lbl_80301AF4;
extern "C" u32 lbl_80302388;
extern "C" u32 lbl_8030238C;

typedef void VFn_80169B1C(u32*, int);
extern "C" void fn_80172264(void* p, char* q);
extern "C" void* fn_801721FC(void* self);
extern "C" void fn_801721F0(u8* p);
extern "C" void fn_80172464(void);
extern "C" void fn_80172444(void);
extern "C" void __ct__Q28JUtility6TColorFv(void);
extern "C" void fn_8017215C(void);
extern "C" void fn_801E0DB8(void* ptr, void* ctor, void* dtor, u32 size, u32 count);
extern void* lbl_80298B14[];
extern void* lbl_80298A58[];
// Element constructors of the J2DTevBlock arrays
extern "C" void __ct__Q28JUtility6TColorFv();
extern "C" void fn_8017215C();
extern "C" void fn_801721F0(u8* p);
extern "C" void fn_80172444();
extern "C" void fn_80172464(void);
extern "C" void fn_801E0DB8(void* arr, void* ctor, void* dtor, u32 size, u32 n); // __construct_array
extern "C" void* lbl_80298980[];
extern "C" void* lbl_80298B14[];
extern "C" char lbl_80202278[];
extern "C" u8 lbl_80301AC8[2];
extern "C" void* fn_801749F0(void* p, void* q);
struct VObj_8016C34C {
    virtual void v0(s32 a);
};
struct VObj_8017814C {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
};
struct UnkVObj_80166424 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(u8);
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual u8 vf18(void*);
};
struct DtorVObj_80166424 {
    virtual void Destroy(int);
};
struct VObj_801788C0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28();
};
struct Msg_801788C0 {
    u8 pad[0xc];
    u32 kind;
};
extern "C" void* lbl_80298644[];
extern "C" void* lbl_80298600[];
extern "C" u8 lbl_80298660[];
extern "C" void fn_8015AB1C(void*);
extern "C" void fn_8016B170(u32*, int);
extern "C" void fn_8015D29C(void*, int);
extern "C" void* JKRThread_construct(void*, int, int, void*);
extern "C" void fn_801C0EEC(void*);
extern "C" u8 lbl_80298304[];

struct VObj_8016CF64 {
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(u8, u32); virtual void vf41(u8, u32, u32);
};

struct Unk80174858Pair {
    u8 x;
    u8 y;
};

struct UnkVObj_801671B0 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual u32 vf5();
    virtual s32 vf6(u32, u32);
    virtual u32 vf7();
    virtual s32 vf8(u32, u32);
};

struct UnkVObj_80167128 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual u32 vf5(void*, u32);
};

struct UnkVObj_801670D0 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual u32 vf5();
};

extern "C" void fn_801BDDBC(void*, void*, int);
extern "C" u8* fn_80166ACC(u8* p);
extern "C" void* fn_80166B1C(void* ptr, s16 param_2);
extern "C" void* fn_8015A9A8(int, void*, int);
extern "C" void fn_801BDE1C(void*, void*, int);
extern "C" void fn_801BDEE4(void*, void*, int);
extern "C" u8 lbl_802982A0[];
extern "C" void* JKRHeap_sSystemHeap;
extern "C" void* lbl_802FF688;
extern "C" void* fn_801664D8(void* ptr, void* param_2);
extern "C" void fn_80166C08(void*, int);
struct Stream_80167618 {
    virtual void vf0(); virtual void vf1(); virtual void vf2();
    virtual s32 vf3(void* buf, s32 len, u32 pos);
    virtual void vf4();
    virtual u32 vf5();
    u8 pad[0x14];
    u8 flag;
};
struct Self_80167618 {
    u8 pad[8];
    Stream_80167618* stream;
    u32 pos;
};
struct Slot_8016AFCC {
    RGB8_8017261C c;
    u8 pad;
};
struct Blk_8016AFCC {
    u32 w0;
    Slot_8016AFCC s[8];
    u32 tail[8];
};
struct VObj_801693F4 {
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9();
};
struct Obj_801693F4 {
    void** vt;
    u8 pad[0xCC];
};
extern "C" void* fn_80166424(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_80166478(void* param_1) {
    if (lbl_802FF688 == nullptr) {
        void* p = fn_8015A9A8(0x7c, JKRHeap_sSystemHeap, 0);
        if (p != nullptr) {
            p = fn_801664D8(p, param_1);
        }
        lbl_802FF688 = p;
    }
    return lbl_802FF688;
}

extern "C" void* fn_801664D8(void* ptr, void* param_2)
{
    void* r31 = ptr;
    JKRThread_construct(ptr, 0x4000, 0x10, param_2);
    *(void**)r31 = (void*)lbl_80298304;
    fn_801C0EEC(((void**)r31)[0xb]);
    return r31;
}

extern "C" void* fn_80166528(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80298304;
        fn_8015D29C(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void fn_8015F228(void* a);
extern "C" void fn_80166728(void* a, u32 b, u32 c, u32 d);
extern "C" u8 lbl_80298290[];
extern "C" void fn_80166588(void) {
    void* sp8;
    u8* self;
    u8* base;
    fn_801BDDBC(lbl_802982A0, lbl_80298290, 4);
    base = lbl_802982A0;
    fn_801BDEE4(base, &sp8, 1);
    self = (u8*)sp8;
    fn_80166728(*(void**)(self + 0x4), *(u32*)(self + 0x8), *(u32*)(self + 0xc), *(u32*)(self + 0x10));
    if (*(s32*)(self + 0x20) != 0) {
        if (*(s32*)(self + 0x20) == 1) {
            fn_8015F228(*(void**)(self + 0x24));
        }
    } else {
        void (*fn)(void*) = *(void (**)(void*))(self + 0x14);
        if (fn) {
            fn(self);
        } else if (*(void**)(self + 0x1c)) {
            fn_801BDE1C(*(void**)(self + 0x1c), (void*)1, 0);
        } else {
            fn_801BDE1C(self + 0x28, (void*)1, 0);
        }
    }
}

extern "C" void fn_80166650(void* p)
{
    fn_801BDE1C(lbl_802982A0, p, 1);
}

#pragma use_lmw_stmw off
extern "C" s32 fn_80166680(u32 a, u32 b, u32 c, u32 d)
{
    u8 buf[0x8];
    u8* p = (u8*)fn_8015A9A8(0x4c, JKRHeap_sSystemHeap, -4);
    if (p != nullptr) {
        p = (u8*)fn_80166ACC(p);
    }
    *(u32*)(p + 0x4) = a;
    *(u32*)(p + 0x8) = b;
    *(u32*)(p + 0xc) = c;
    *(u32*)(p + 0x10) = d;
    *(u32*)(p + 0x14) = 0;
    fn_801BDE1C(lbl_802982A0, p, 1);
    fn_801BDEE4(p + 0x28, buf, 1);
    fn_80166B1C(p, 1);
    return 1;
}

extern "C" void fn_80166728(void* a, u32 b, u32 c, u32 d)
{
    s32 r = fn_80166A54();
    if (r == 1) {
        fn_801667B4(a, b, c, d);
    } else if (r == 2) {
        fn_80166970(a, b, c, d);
    }
}

extern "C" void fn_801667B4(void* a, u32 b, u32 count, u32 skip) {
    u8* src = (u8*)a;
    u8* dst = (u8*)b;
    s32 mask;
    s32 pos;
    s32 size = (src[4] << 24) | (src[5] << 16) | (src[6] << 8) | src[7];
    s32 link = (src[8] << 24) | (src[9] << 16) | (src[10] << 8) | src[11];
    s32 data = (src[12] << 24) | (src[13] << 16) | (src[14] << 8) | src[15];
    pos = 0;
    u32 bits = 0;
    mask = 16;
    u32 flags;
    if (!count) return;
    if (skip > size) return;
    do {
        if (!bits) {
            u8* p = src + mask;
            flags = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
            mask += 4;
            bits = 32;
        }
        if (flags & 0x80000000) {
            if (!skip) {
                dst[pos] = src[data];
                if (!--count) return;
            } else {
                skip--;
            }
            pos++;
            data++;
        } else {
            u8* p = src + link;
            s32 code = (p[0] << 8) | p[1];
            link += 2;
            s32 back = pos - (code & 0xfff);
            s32 len = code >> 12;
            if (len == 0) {
                len = src[data] + 18;
                data++;
            } else {
                len += 2;
            }
            if (len > size - pos) len = size - pos;
            for (s32 i = 0; i < len; i++) {
                if (!skip) {
                    dst[pos] = dst[back - 1];
                    if (!--count) return;
                } else {
                    skip--;
                }
                pos++;
                back++;
            }
        }
        flags <<= 1;
        bits--;
    } while (pos < size);
}

extern "C" void fn_80166970(void* a, u32 b, u32 c, u32 d) {
    u8* self = (u8*)a;
    u8* src;
    u8* dst = (u8*)b;
    u8* end;
    u8* back;
    s32 bits = 0;
    u32 flags;
    s32 len;
    u32 count = c;
    u32 skip = d;

    end = dst + *(u32*)(self + 4) - skip;
    if (count == 0) {
        return;
    }
    if (skip > *(u32*)self) {
        return;
    }
    src = self + 0x10;
    for (;;) {
        if (bits == 0) {
            bits = 8;
            flags = *src++;
        }
        if (flags & 0x80) {
            if (skip == 0) {
                count--;
                *dst++ = *src;
                if (count == 0) {
                    return;
                }
            } else {
                skip--;
            }
            src++;
        } else {
            u8 b1;
            u8 b0 = src[0];
            b1 = src[1];
            src += 2;
            back = dst - (((b0 << 8) & 0xf00) | b1);
            len = b0 >> 4;
            if (len == 0) {
                len = *src++ + 0x12;
            } else {
                len += 2;
            }
            do {
                if (skip == 0) {
                    count--;
                    *dst++ = back[-1];
                    if (count == 0) {
                        return;
                    }
                } else {
                    skip--;
                }
                back++;
                len--;
            } while (len != 0);
        }
        flags <<= 1;
        bits--;
        if (dst == end) {
            return;
        }
    }
}

#pragma use_lmw_stmw reset

extern "C" u8* fn_80166ACC(u8* p)
{
    fn_801BDDBC(p + 0x28, p + 0x48, 1);
    *(u32*)(p + 0x14) = 0;
    *(u32*)(p + 0x1c) = 0;
    *(u8**)(p + 0x18) = p;
    *(u32*)(p + 0x20) = 0;
    return p;
}

extern "C" void* fn_80166B1C(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

#pragma dont_inline on
extern "C" void fn_80166B58(u32* param_1, u32 param_2)
{
	param_1[1] = 0;
	*param_1 = param_2;
	param_1[2] = 0;
	param_1[3] = 0;
}

#pragma dont_inline reset
extern "C" u32 fn_80166FC4(void*, void*);
extern "C" void* fn_80166B70(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        if (*(void**)((u8*)param_1 + 4) != nullptr) {
            fn_80166FC4(*(void**)((u8*)param_1 + 4), param_1);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

#pragma dont_inline on
extern "C" void fn_80166C70(void* param_1) {
    *(u32*)param_1 = 0;
    *(u32*)((u8*)param_1 + 4) = 0;
    *(u32*)((u8*)param_1 + 8) = 0;
}
#pragma dont_inline reset

extern "C" u32 JSUPtrList_prepend(void** param_1, void* param_2) {
    u32 uVar1 = (*(void**)((u8*)param_2 + 4) == nullptr);
    if (!uVar1) {
        uVar1 = fn_80166FC4(*(void**)((u8*)param_2 + 4), param_2);
    }
    if ((uVar1 & 0xff) != 0) {
        if ((u32)param_1[2] == 0) {
            *(void***)((u8*)param_2 + 4) = param_1;
            *(u32*)((u8*)param_2 + 8) = 0;
            *(u32*)((u8*)param_2 + 0xc) = 0;
            param_1[1] = param_2;
            *param_1 = param_2;
            param_1[2] = (void*)1;
        } else {
            *(void***)((u8*)param_2 + 4) = param_1;
            *(u32*)((u8*)param_2 + 8) = 0;
            *(void**)((u8*)param_2 + 0xc) = *param_1;
            *(void**)((u8*)*param_1 + 8) = param_2;
            *param_1 = param_2;
            param_1[2] = (void*)((u32)param_1[2] + 1);
        }
    }
    return uVar1;
}

extern "C" u32 fn_80166DF4(JSUPtrList* list, JSUPtrLink* before, JSUPtrLink* node) {
    if (before == list->mHead) {
        u32 ok = (u32)__cntlzw((u32)node->mPtrList) >> 5;
        if (!(u8)ok)
            ok = fn_80166FC4(node->mPtrList, node);
        if ((u8)ok) {
            if (list->mLinkCount == 0) {
                node->mPtrList = list;
                node->mPrev = nullptr;
                node->mNext = nullptr;
                list->mHead = list->mTail = node;
                list->mLinkCount = 1;
            } else {
                node->mPtrList = list;
                node->mPrev = nullptr;
                node->mNext = list->mHead;
                list->mHead->mPrev = node;
                list->mHead = node;
                list->mLinkCount++;
            }
        }
        return ok;
    }
    if (before == nullptr) {
        u32 ok = (u32)__cntlzw((u32)node->mPtrList) >> 5;
        if (!(u8)ok)
            ok = fn_80166FC4(node->mPtrList, node);
        if ((u8)ok) {
            if (list->mLinkCount == 0) {
                node->mPtrList = list;
                node->mPrev = nullptr;
                node->mNext = nullptr;
                list->mHead = list->mTail = node;
                list->mLinkCount = 1;
            } else {
                node->mPtrList = list;
                node->mPrev = list->mTail;
                node->mNext = nullptr;
                list->mTail->mNext = node;
                list->mTail = node;
                list->mLinkCount++;
            }
        }
        return ok;
    }
    if (before->mPtrList != list)
        return false;
    u32 ok = (u32)__cntlzw((u32)node->mPtrList) >> 5;
    if (!(u8)ok)
        ok = fn_80166FC4(node->mPtrList, node);
    if ((u8)ok) {
        JSUPtrLink* prev = before->mPrev;
        node->mPtrList = list;
        node->mPrev = prev;
        node->mNext = before;
        prev->mNext = node;
        before->mPrev = node;
        list->mLinkCount++;
    }
    return ok;
}

extern "C" u32 fn_80166FC4(void* p_list, void* p_node)
{
    u32* list = (u32*)p_list;
    u32* node = (u32*)p_node;
    u32 r = __cntlzw((u32)list - node[1]);
    if ((u8)(r >> 5)) {
        if (list[2] == 1) {
            list[0] = 0;
            list[1] = 0;
        } else if ((u32)node == list[0]) {
            ((u32*)node[3])[2] = 0;
            list[0] = node[3];
        } else if ((u32)node == list[1]) {
            ((u32*)node[2])[3] = 0;
            list[1] = node[2];
        } else {
            ((u32*)node[2])[3] = node[3];
            ((u32*)node[3])[2] = node[2];
        }
        node[1] = 0;
        list[2] = list[2] - 1;
    }
    return r >> 5;
}

#pragma dont_inline on
extern "C" void* fn_80167074(void* ptr, s16 param_2) {
    extern void* lbl_8029839C[];
    extern void* lbl_80298390[];
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029839C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80298390;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
#pragma dont_inline reset

#pragma dont_inline on
extern "C" void read__14JSUInputStreamFPvl(UnkVObj_801670D0* self, u32 unused, s32 n)
{
    s32 v = self->vf5();
    if (v != n) {
        *((u8*)self + 4) |= 1;
    }
}
#pragma dont_inline reset

extern "C" s32 fn_80167128(UnkVObj_80167128* self, s32 n)
{
    s32 i;
    u8 buf[8];
    for (i = 0; i < n; i++) {
        if (self->vf5(buf, 1) != 1) {
            *((u8*)self + 4) |= 1;
            break;
        }
    }
    return i;
}

#pragma dont_inline on
extern "C" s32 fn_801671B0(UnkVObj_801671B0* param_1, u32 param_2) {
    u32 size = param_1->vf5();
    u32 aligned = param_2 + size;
    aligned = (aligned - 1) & ~(param_2 - 1);
    s32 diff = aligned - size;
    if (diff != 0) {
        s32 r = param_1->vf6(aligned, 0);
        if (r != diff) {
            *((u8*)param_1 + 4) |= 1;
        }
    }
    return diff;
}
#pragma dont_inline reset

extern void* lbl_8029836C[];
extern "C" void* fn_80167398(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029836C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8029839C;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_80298390;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80167404(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80298390;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8016744C(int param_1, int param_2, int param_3)
{
	*(int*)(param_1 + 0x8) = param_2;
	*(int*)(param_1 + 0xc) = param_3;
	*(int*)(param_1 + 0x10) = 0;
}

extern "C" void* memcpy(void*, const void*, unsigned long);
extern "C" int fn_80167460(int param_1, void* param_2, int param_3)
{
	int pos = *(int*)(param_1 + 0x10);
	int cap = *(int*)(param_1 + 0xc);

	if (pos + param_3 > cap) {
		param_3 = cap - pos;
	}

	if (param_3 > 0) {
		memcpy(param_2, (void*)(*(int*)(param_1 + 0x8) + pos), param_3);
		*(int*)(param_1 + 0x10) = *(int*)(param_1 + 0x10) + param_3;
	}

	return param_3;
}

extern "C" int fn_80167554(int p) { return *(int*)(p + 0xc); }

extern "C" int fn_8016755C(int param_1) {
  return *(int *)(param_1 + 0x10);
}

extern char lbl_80298440[];
extern "C" void* fn_80167564(void** param_1, s16 param_2) {
    if (param_1 != nullptr) {
        param_1[0] = (void*)lbl_80298440;
        if (param_1 != nullptr) {
            param_1[0] = (void*)lbl_8029836C;
            fn_80167074(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" s32 fn_80167618(Self_80167618* self, void* buf, s32 len) {
    s32 result = 0;
    if (self->stream->flag != 0) {
        if ((u32)(self->pos + len) > self->stream->vf5()) {
            len = self->stream->vf5() - self->pos;
        }
        if (len > 0) {
            result = self->stream->vf3(buf, len, self->pos);
            if (result < 0) {
                return 0;
            }
            self->pos += result;
        }
    }
    return result;
}

extern "C" s32 fn_801676F8(Self_80167618* self, s32 arg1, s32 mode) {
    s32 old = self->pos;
    switch (mode) {
    case 0:
        self->pos = arg1;
        break;
    case 2:
        self->pos = self->stream->vf5() - arg1;
        break;
    case 1:
        self->pos = old + arg1;
        break;
    }
    if ((s32)self->pos < 0) {
        self->pos = 0;
    }
    if ((s32)self->pos > (s32)self->stream->vf5()) {
        self->pos = self->stream->vf5();
    }
    return (s32)self->pos - old;
}

extern "C" int fn_80167810(int p) { return *(int*)(p + 0xc); }

extern void* lbl_802911A0[];
extern "C" void* fn_80167880(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802911A0;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma use_lmw_stmw off
extern "C" bool fn_801678C8(JGadget::binary::TParse_header_block* self, const void** ppData, u32 flags) {
    u32 count, size;
    if (ppData == nullptr || *ppData == nullptr) {
        return false;
    }
    bool check, result;
    result = check = false;
    check = self->checkNext(ppData, &count, flags);
    result = check;
    if (!(flags & 1) && !check) {
        return check;
    }
    while (count > 0) {
        check = false;
        if (self->parseBlock_next(ppData, &size, flags) && result) {
            check = true;
        }
        result = check;
        if (!(flags & 2) && !check) {
            return check;
        }
        count--;
    }
    return result;
}
#pragma use_lmw_stmw reset
extern "C" void* fn_801679DC(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80167A94(List_80167A94* self, u32* arg1) {
    List_80167A94 tmp;
    Link_80167A94* cur;
    Link_80167A94* nx;
    Link_80167A94* target;

    target = (Link_80167A94*)*arg1;
    tmp.head.next = &tmp.head;
    tmp.head.prev = &tmp.head;
    tmp.count = 0;
    cur = self->head.next;
    while (cur != &self->head) {
        if (cur == target) {
            nx = cur->next;
            if (cur != &tmp.head && nx != &tmp.head) {
                nx->prev = cur->prev;
                cur->prev->next = nx;
                self->count -= 1;
                cur->next = &tmp.head;
                cur->prev = tmp.head.prev;
                tmp.head.prev->next = cur;
                tmp.head.prev = cur;
                tmp.count += 1;
            }
            cur = nx;
        } else {
            cur = cur->next;
        }
    }
}

extern "C" void* fn_8015A90C(u32 size); // operator new
extern "C" void* __nw__FUl(u32);
extern "C" void* __nw__FUli(u32 size, int align); // operator new with an alignment
// Constructors of J2DTevBlock1, 2, 4, 8 and 16.
extern "C" void* fn_8016B420(void* self);
extern "C" void* fn_8016C23C(u8* self);
extern "C" void* fn_8016D604(u8* self);
extern "C" void* fn_8016ED6C(u8* self);
extern "C" void* fn_801705BC(u8* self);

extern "C" void* lbl_80298600[]; // J2DIndBlock's vtable
extern void* lbl_80298698[];     // J2DIndBlockFull's vtable
extern void* lbl_802985C8[];     // J2DIndBlockNull's vtable
// Constructors and destructors of NaviJ2DIndTexOrder, NaviJ2DIndTexMtx and NaviJ2DIndTexCoordScale.
extern "C" void fn_8016AE10(u8* p);
extern "C" void fn_8016ADD0(u8* p);
extern "C" void* fn_8016AD94(void* ptr, s16 param_2);
extern "C" void fn_8016AD7C(u8* p);
extern "C" void* fn_8016AD40(void* ptr, s16 param_2);

// Elements of J2DIndBlockFull with their constructors and destructors.
struct NaviJ2DIndTexOrderObj : NaviJ2DIndTexOrder {
    NaviJ2DIndTexOrderObj(); // fn_8016AE10
};

struct NaviJ2DIndTexMtxObj : NaviJ2DIndTexMtx {
    NaviJ2DIndTexMtxObj();  // fn_8016ADD0
    ~NaviJ2DIndTexMtxObj(); // fn_8016AD94
};

struct NaviJ2DIndTexCoordScaleObj : NaviJ2DIndTexCoordScale {
    NaviJ2DIndTexCoordScaleObj();  // fn_8016AD7C
    ~NaviJ2DIndTexCoordScaleObj(); // fn_8016AD40
};

// J2DIndBlock: only the virtual functions needed here.
struct NaviJ2DIndBlock {
    NaviJ2DIndBlock() {}
    virtual void initialize(); // 0x08
    virtual ~NaviJ2DIndBlock();
};

struct NaviJ2DIndBlockNull : NaviJ2DIndBlock {
    NaviJ2DIndBlockNull() {}
    virtual void initialize();
    virtual ~NaviJ2DIndBlockNull();
};

struct NaviJ2DIndBlockFullNew : NaviJ2DIndBlock {
    NaviJ2DIndBlockFullNew() { initialize(); }
    virtual void initialize();
    virtual ~NaviJ2DIndBlockFullNew();

    /* 0x04 */ u8 texStageNum;
    /* 0x05 */ NaviJ2DIndTexOrderObj texOrders[4];
    /* 0x10 */ NaviJ2DIndTexMtxObj texMtxs[3];
    /* 0x64 */ NaviJ2DIndTexCoordScaleObj texCoordScales[4];
}; // size 0x6C
extern f32 lbl_80301A78; // 0.0f
// GXPosition3f32 with plain value parameters, as in the SDK's GXFifo.h.
static inline void NaviPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}
// JGadget::TVector_pointer_void
struct NaviPointerVector {
    u32 mAllocator;
    u32* mBegin;
    u32* mEnd;
    u32 mCapacity;
    u32 (*mExtend)(u32 capacity, u32 size, u32 count);

    // Frees the buffer it holds when it goes out of scope.
    struct Deallocator {
        NaviPointerVector* mOwner;
        u32* mBuffer;
        Deallocator(NaviPointerVector* owner, u32* buffer) : mOwner(owner), mBuffer(buffer) {}
        ~Deallocator() { fn_8015AB1C(mBuffer); }
    };

    u32* end() { return mEnd; }
    u32 size() const {
        if (mBegin == nullptr) {
            return 0;
        }
        return mEnd - mBegin;
    }
    u32 getExtendedSize(u32 count) const {
        u32 oldSize = size();
        u32 needed = oldSize + count;
        u32 extended = mExtend(mCapacity, oldSize, count);
        return needed > extended ? needed : extended;
    }
    static u32* copyBackward(u32* first, u32* last, u32* dst) {
        while (last > first) {
            *--dst = *--last;
        }
        return dst;
    }
    static void destroyRange(u32* first, u32* last) {
        for (; first != last; ++first) {
        }
    }
    static u32* copy(u32* first, u32* last, u32* dst) {
        for (; first < last; ++first, ++dst) {
            *dst = *first;
        }
        return dst;
    }
    void destroy(u32* first) {
        for (; first != mEnd; ++first) {
        }
    }
    u32* erase(u32* first, u32* last) {
        u32* it = copy(last, mEnd, first);
        destroy(it);
        mEnd = it;
        return first;
    }
    void clear() { erase(mBegin, mEnd); }
};
inline void NaviPointerVector_dt(NaviPointerVector* self) {
    if (self != nullptr) {
        self->clear();
        fn_8015AB1C(self->mBegin);
    }
}

extern "C" s32 fn_80167B7C(void* a, s32 b) { return b << 1; }

extern "C" void* fn_80167BB0(NaviPointerVector* self, s16 flag) {
    if (self != nullptr) {
        NaviPointerVector_dt(self);
        if (flag > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" void fn_80168280(void);
extern "C" u32* fn_80167E08(NaviPointerVector* self, u32* pos, u32 count);
extern "C" void fn_80167CB8(void) {
    fn_80168280();
}

extern "C" u32* fn_80167CD8(NaviPointerVector* self, u32* first, u32* last) {
    return self->erase(first, last);
}

extern "C" void fn_80167D90(u8* param_1, u32 param_2, u32 param_3, u32* param_4) {
    if (param_3 != 0) {
        u32* p = fn_80167E08((NaviPointerVector*)param_1, (u32*)param_2, param_3);
        if (p != *(u32**)(param_1 + 8)) {
            u32 v = *param_4;
            for (u32 i = param_3; i != 0; i--) {
                if (p != nullptr) {
                    *p = v;
                }
                p++;
            }
        }
    }
}

#pragma use_lmw_stmw off
extern "C" u32* fn_80167E08(NaviPointerVector* self, u32* pos, u32 count) {
    // The integer copies of the positions keep them apart from the pointers they come from.
    u32 first = (u32)pos;
    u32* dst;
    u32* end;
    u32* src2;
    if (count == 0) {
        return pos;
    }
    if (count + self->size() <= self->mCapacity) {
        u32* newEnd = (u32*)first + count;
        if (newEnd < self->mEnd) {
            u32* src = self->mEnd - count;
            NaviPointerVector::copy(src, self->mEnd, self->mEnd);
            NaviPointerVector::copyBackward((u32*)first, src, self->mEnd);
            NaviPointerVector::destroyRange((u32*)first, newEnd);
            self->mEnd += count;
            return pos;
        } else {
            NaviPointerVector::copy((u32*)first, self->mEnd, newEnd);
            NaviPointerVector::destroyRange((u32*)first, self->mEnd);
            self->mEnd += count;
            return pos;
        }
    }
    u32 capacity = self->getExtendedSize(count);
    u32* buffer = (u32*)fn_8015A90C(capacity * sizeof(u32));
    if (buffer == nullptr) {
        return self->end();
    }
    NaviPointerVector::Deallocator deallocator(self, buffer);
    u32* gap = NaviPointerVector::copy(self->mBegin, (u32*)first, buffer);
    u32 inserted = (u32)gap;
    dst = gap + count;
    end = self->mEnd;
    for (src2 = (u32*)first; src2 < end; ++src2, ++dst) {
        *dst = *src2;
    }
    NaviPointerVector::destroyRange(self->mBegin, self->mEnd);
    deallocator.mBuffer = self->mBegin;
    self->mEnd = buffer + (count + (self->mEnd - self->mBegin));
    self->mBegin = buffer;
    self->mCapacity = capacity;
    return (u32*)inserted;
}

extern "C" void fn_80168414(J2DGrafContext* self) {
    GXSetNumIndStages(0);
    for (int i = 0; i < 16; i++) {
        GXSetTevDirect((GXTevStageID)i);
    }

    GXSetZCompLoc(0);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetZMode(0, GX_LEQUAL, 0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);

    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetCullMode(GX_CULL_NONE);

    GXLoadPosMtxImm(self->mPosMtx, 0);
    Mtx m;
    fn_801C5D48(m);
    GXLoadTexMtxImm(m, 60, GX_MTX3x4);

    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, 0, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);

    GXSetCurrentMtx(0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 60, 0, 125);

    fn_801DA39C(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_RGBA4, 0);
    fn_801DA39C(GX_VTXFMT0, GX_VA_CLR0, GX_POS_XYZ, GX_RGBA8, 0);
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX0, GX_POS_XYZ, GX_RGBX8, 0xF);
    fn_801DA39C(GX_VTXFMT0, GX_VA_TEX1, GX_POS_XYZ, GX_RGBX8, 0xF);

    GXSetLineWidth(self->mLineWidth, GX_TO_ZERO);

    GXClearVtxDesc();
    fn_801D9F18(GX_VA_POS, GX_DIRECT);
    fn_801D9F18(GX_VA_CLR0, GX_DIRECT);
    fn_801D9F18(GX_VA_TEX0, GX_NONE);
}

extern "C" double fn_801E973C(double x);
extern "C" void fn_801685F0(J2DGrafContext* self) {
    JGeometry::TBox2<f32> maxBounds(0.0f, 0.0f, 1024.0f, 1024.0f);
    JGeometry::TBox2<f32> curBounds(self->mScissorBounds);
    self->mScissorBounds.intersect(maxBounds);
    curBounds.absolute();
    if (curBounds.intersect(maxBounds)) {
        curBounds.i.x = (u32)curBounds.i.x;
        curBounds.i.y = (u32)curBounds.i.y;
        curBounds.f.x = (f32)fn_801E973C(curBounds.f.x);
        curBounds.f.y = (f32)fn_801E973C(curBounds.f.y);
        GXSetScissor((u32)curBounds.i.x, (u32)curBounds.i.y, (u32)curBounds.getWidth(), (u32)curBounds.getHeight());
    } else {
        GXSetScissor(0, 0, 0, 0);
    }
}

extern "C" void fn_801688F0(J2DGrafContext* self, JUtility::TColor colorTL, JUtility::TColor colorTR, JUtility::TColor colorBR, JUtility::TColor colorBL) {
    self->mColorTL = colorTL;
    self->mColorTR = colorTR;
    self->mColorBR = colorBR;
    self->mColorBL = colorBL;

    self->_B0.mType = 1;
    self->_B0.mSrcFactor = 4;
    self->_B0.mDestFactor = 5;
    self->mLinePart.mType = 1;
    self->mLinePart.mSrcFactor = 4;
    self->mLinePart.mDestFactor = 5;
    self->mBoxPart.mType = 1;
    self->mBoxPart.mSrcFactor = 4;
    self->mBoxPart.mDestFactor = 5;

    if ((u8)u32(self->mColorTL) != 0xFF) {
        return;
    }
    self->_B0.mType = 0;
    self->_B0.mSrcFactor = 1;
    self->_B0.mDestFactor = 0;

    if ((u8)u32(self->mColorBR) != 0xFF) {
        return;
    }
    self->mLinePart.mType = 0;
    self->mLinePart.mSrcFactor = 1;
    self->mLinePart.mDestFactor = 0;

    if ((u8)u32(self->mColorTR) != 0xFF) {
        return;
    }
    if ((u8)u32(self->mColorBL) != 0xFF) {
        return;
    }
    self->mBoxPart.mType = 0;
    self->mBoxPart.mSrcFactor = 1;
    self->mBoxPart.mDestFactor = 0;
}

extern "C" void fn_801DA39C(s32 vtxfmt, s32 attr, s32 cnt, s32 type, u8 frac);
extern "C" void fn_80168A38(u8* self, const f32* box) {
    GXSetBlendMode((GXBlendMode)self[0xb6], (GXBlendFactor)self[0xb7], (GXBlendFactor)self[0xb8], GX_LO_SET);
    GXLoadPosMtxImm((MtxPtr)(self + 0x80), 0);
    fn_801DA39C(0, 9, 1, 4, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    NaviPosition3f32(box[0], box[1], 0.0f);
    GXColor1u32(*(u32*)(self + 0x24));
    NaviPosition3f32(box[2], box[1], 0.0f);
    GXColor1u32(*(u32*)(self + 0x28));
    NaviPosition3f32(box[2], box[3], 0.0f);
    GXColor1u32(*(u32*)(self + 0x30));
    NaviPosition3f32(box[0], box[3], 0.0f);
    GXColor1u32(*(u32*)(self + 0x2c));
    GXEnd();
    fn_801DA39C(0, 9, 1, 3, 0);
}

extern "C" void fn_80168B40(u8* self, const f32* box) {
    GXSetBlendMode((GXBlendMode)self[0xb6], (GXBlendFactor)self[0xb7], (GXBlendFactor)self[0xb8], GX_LO_SET);
    GXLoadPosMtxImm((MtxPtr)(self + 0x80), 0);
    fn_801DA39C(0, 9, 1, 4, 0);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    NaviPosition3f32(box[0], box[1], 0.0f);
    GXColor1u32(*(u32*)(self + 0x24));
    NaviPosition3f32(box[2], box[1], 0.0f);
    GXColor1u32(*(u32*)(self + 0x28));
    NaviPosition3f32(box[2], box[3], 0.0f);
    GXColor1u32(*(u32*)(self + 0x30));
    NaviPosition3f32(box[0], box[3], 0.0f);
    GXColor1u32(*(u32*)(self + 0x2c));
    NaviPosition3f32(box[0], box[1], 0.0f);
    GXColor1u32(*(u32*)(self + 0x24));
    GXEnd();
    fn_801DA39C(0, 9, 1, 3, 0);
}

#pragma dont_inline on
extern "C" void fn_80168C60(u8* self, Vec2_80168C60 pos) {
    struct Helper {
        void line(u8* s, Vec2_80168C60 start, Vec2_80168C60 end) {
            GXSetBlendMode((GXBlendMode)s[0xb3], (GXBlendFactor)s[0xb4], (GXBlendFactor)s[0xb5], GX_LO_SET);
            GXLoadPosMtxImm((MtxPtr)(s + 0x80), 0);
            fn_801DA39C(0, 9, 1, 4, 0);
            GXBegin(GX_LINES, GX_VTXFMT0, 2);
            *(volatile f32*)0xCC008000 = start.x;
            *(volatile f32*)0xCC008000 = start.y;
            *(volatile f32*)0xCC008000 = 0.0f;
            *(volatile u32*)0xCC008000 = *(u32*)(s + 0x24);
            *(volatile f32*)0xCC008000 = end.x;
            *(volatile f32*)0xCC008000 = end.y;
            *(volatile f32*)0xCC008000 = lbl_80301A78;
            *(volatile u32*)0xCC008000 = *(u32*)(s + 0x2c);
            fn_801DA39C(0, 9, 1, 3, 0);
        }
    };

    Helper h;
    h.line(self, *(Vec2_80168C60*)(self + 0x38), pos);
    *(f32*)(self + 0x38) = pos.x;
    *(f32*)(self + 0x3c) = pos.y;
}
#pragma dont_inline reset

#pragma use_lmw_stmw reset
extern "C" void fn_8015AB1C(void* ptr);
extern void* lbl_80298520[];
extern "C" void* fn_80168D68(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80298520;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" f32 lbl_80301AF8;
extern "C" f32 lbl_80301B20;
extern "C" void* lbl_80298C88[];
extern "C" void fn_80176610(void* p);
extern "C" void fn_80176E24(void* p, int mode);
extern "C" int fn_80168DF8()
{
	return 0;
}

extern "C" void fn_80168E00(void)
{
}

extern "C" void fn_801682D8(void* p, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_80168A0C(void* p, u8 v);
extern "C" void* lbl_80298574[];
extern "C" f32 lbl_80301A90;
extern "C" void* fn_80168E64(void* self, f32 unused0, f32 unused1, f32 a, f32 b, f32 c, f32 d) {
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp;

    fn_801682D8(self, unused0, unused1, a, b);
    sp10 = a;
    temp = -d;
    sp8 = lbl_80301A90;
    spC = lbl_80301A90;
    *(void**)self = lbl_80298574;
    *(u32*)((u8*)self + 0xbc) = *(u32*)&sp8;
    sp14 = b;
    *(u32*)((u8*)self + 0xc0) = *(u32*)&spC;
    *(u32*)((u8*)self + 0xc4) = *(u32*)&sp10;
    *(u32*)((u8*)self + 0xc8) = *(u32*)&sp14;
    *(f32*)((u8*)self + 0xcc) = temp;
    *(f32*)((u8*)self + 0xd0) = -c;
    ((UnkVObj_80166424*)self)->vf7();
    return self;
}

#pragma fp_contract off
extern "C" void fn_80169010(J2DOrthoGraph* self, JGeometry::TBox2<f32>* param_0, const JGeometry::TBox2<f32>* param_1) {
    f32 widthPower = self->getWidthPower();
    f32 heightPower = self->getHeightPower();
    f32 ix = self->mBounds.i.x >= 0 ? self->mBounds.i.x : 0;
    f32 iy = self->mBounds.i.y >= 0 ? self->mBounds.i.y : 0;
    f32 f0 = ix + widthPower * (param_1->i.x - self->mOrtho.i.x);
    f32 f2 = ix + widthPower * (param_1->f.x - self->mOrtho.i.x);
    f32 f1 = iy + heightPower * (param_1->i.y - self->mOrtho.i.y);
    f32 f3 = iy + heightPower * (param_1->f.y - self->mOrtho.i.y);
    param_0->set(f0, f1, f2, f3);
    param_0->intersect(self->mScissorBounds);
}

extern "C" void fn_8016912C(f32 param_0, f32 param_1, f32 param_2, f32 param_3, JUtility::TColor color, int line_width) {
    struct Base {
        void** vt;
        u8 pad[0xb8];
        Base(f32 a, f32 b, f32 c, f32 d) { fn_801682D8(this, a, b, c, d); }
        ~Base() { vt = lbl_80298520; }
        void setLineWidth(u8 w) { fn_80168A0C(this, w); }
        void setColor(JUtility::TColor c) { fn_801688F0((J2DGrafContext*)this, c, c, c, c); }
        void moveTo(JGeometry::TVec2f pos) { *(JGeometry::TVec2f*)((u8*)this + 0x38) = pos; }
        void moveTo(f32 x, f32 y) { moveTo(JGeometry::TVec2f(x, y)); }
        void lineTo(f32 x, f32 y) {
            struct LocalVec : Vec2_80168C60 {
                LocalVec(f32 ix, f32 iy) { x = ix; y = iy; }
            };
            fn_80168C60((u8*)this, LocalVec(x, y));
        }
    };
    struct Derived : Base {
        u8 pad2[0x18];
        Derived() : Base(0.0f, 0.0f, 0.0f, 0.0f) {
            vt = lbl_80298574;
            ((VObj_801693F4*)this)->vf7();
        }
        ~Derived() { vt = lbl_80298574; }
    };
    Derived oGrph;
    oGrph.setLineWidth(line_width);
    oGrph.setColor(color);
    oGrph.moveTo(param_0, param_1);
    oGrph.lineTo(param_2, param_3);
}

#pragma fp_contract reset
extern "C" void fn_80168B40(u8* self, const f32* box);
extern "C" void fn_801693F4(void* a, u32* b, s32 c) {
    Obj_801693F4 obj;
    Obj_801693F4* p = &obj;

    fn_801682D8(p, lbl_80301A90, lbl_80301A90, lbl_80301A90, lbl_80301A90);
    p->vt = lbl_80298574;
    ((VObj_801693F4*)p)->vf7();
    JUtility::TColor color(*b);
    fn_801688F0((J2DGrafContext*)p, (u32)color, (u32)color, (u32)color, (u32)color);
    fn_80168A0C(p, c);
    fn_80168B40((u8*)p, (const f32*)a);
    p->vt = lbl_80298574;
    p->vt = lbl_80298520;
}

extern "C" BOOL fn_801694D8(void);
extern "C" BOOL fn_801694D8(void)
{
    return TRUE;
}

extern "C" void fn_801DF378(unsigned char*, int, unsigned char);
extern "C" void fn_801694E0(unsigned char *param_1, int param_2)
{
	fn_801DF378(param_1 + 0x24, param_2 * 3 + 0x1e, *param_1);
}

extern "C" f64 fn_801E98A8(f64 angle);
extern "C" f64 fn_801E9E10(f64 angle);
#pragma push
#pragma fp_contract off
extern "C" void fn_80169578(void* self, const f32* srt, const f32* c, Mtx m) {
    f32 angle = 3.14159265f * srt[2] / 180.0f;
    m[0][0] = srt[0] * (f32)fn_801E98A8(angle);
    m[0][1] = -srt[0] * (f32)fn_801E9E10(angle);
    m[0][2] = 0.0f;
    f32 sinX = (f32)fn_801E9E10(angle);
    f32 cosX = (f32)fn_801E98A8(angle);
    f32 x = c[0];
    m[0][3] = srt[3] + (x + (x * (-srt[0] * cosX) + c[1] * (srt[0] * sinX)));
    m[1][0] = srt[1] * (f32)fn_801E9E10(angle);
    m[1][1] = srt[1] * (f32)fn_801E98A8(angle);
    m[1][2] = 0.0f;
    f32 cosY = (f32)fn_801E98A8(angle);
    f32 sinY = (f32)fn_801E9E10(angle);
    m[1][3] = srt[4] + (c[1] + (c[0] * (-srt[1] * sinY) - c[1] * (srt[1] * cosY)));
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
}
#pragma pop

extern "C" f64 fn_801E98A8(f64);
extern "C" f64 fn_801E9E10(f64);
#pragma push
#pragma fp_contract off
extern "C" void fn_80169710(void* self, const f32* srt, Mtx m) {
    f32 angle = 3.14159265f * srt[2] / 180.0f;
    m[0][0] = srt[0] * (f32)fn_801E98A8(angle);
    m[0][1] = srt[1] * (f32)fn_801E9E10(angle);
    m[0][2] = 0.0f;
    f32 sinX = (f32)fn_801E9E10(angle);
    f32 cosX = (f32)fn_801E98A8(angle);
    f32 y0 = (srt[4] - 0.5f + srt[1]);
    m[0][3] = 0.5f + ((srt[3] - 0.5f) * cosX - y0 * sinX);
    m[1][0] = -srt[0] * (f32)fn_801E9E10(angle);
    m[1][1] = srt[1] * (f32)fn_801E98A8(angle);
    m[1][2] = 0.0f;
    f32 cosY = (f32)fn_801E98A8(angle);
    f32 sinY = (f32)fn_801E9E10(angle);
    f32 y1 = (srt[4] - 0.5f + srt[1]);
    m[1][3] = 0.5f + (-(srt[3] - 0.5f) * sinY - y1 * cosY);
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
}
#pragma pop

extern "C" void fn_801DE01C(u8 a, u8 b, u8 c);
extern "C" void fn_8016991C(u8* p, s32 x)
{
    fn_801DE01C((u8)x, p[0], p[1]);
}

extern "C" void fn_801DE160(u8 a, u8 b, u8 c);
extern "C" void fn_8016994C(u8* p, s32 x)
{
    fn_801DE160((u8)x, p[0], p[1]);
}

extern "C" int fn_8016997C()
{
	return 0;
}

extern "C" int fn_80169984()
{
	return 0;
}

extern "C" int fn_8016998C()
{
	return 0;
}

extern "C" int fn_80169994()
{
	return 0;
}

extern "C" int fn_8016999C()
{
	return 0;
}

extern "C" int fn_801699A4()
{
	return 0;
}

extern "C" int fn_801699AC()
{
	return 0;
}

extern "C" int fn_801699B4(void) {
    return 0xFFFF;
}

extern "C" int fn_801699C0(void) {
    return 0xFFFF;
}

extern "C" int fn_801699CC(void)
{
    return 1;
}

extern "C" int fn_801699D4()
{
	return 0;
}

extern "C" int fn_801699DC()
{
	return 0;
}

extern "C" int fn_801699E4()
{
	return 0;
}

extern "C" int fn_801699EC()
{
	return 0;
}

extern "C" int fn_801699F4()
{
	return 0;
}

extern "C" void fn_8016AD10(u8*);
extern "C" void fn_8016AD30(u8*);
extern "C" void fn_8016AE2C(void*);
extern "C" void fn_8016AFCC(void*);
extern "C" void fn_801720B8(void*);
extern "C" u8 lbl_80298BE0[];
extern "C" u8 lbl_80301AD0[4];
extern "C" void* fn_801699FC(u8* self) {
    extern u16 lbl_80301ADE;
    *(void**)self = lbl_80298644;
    *(void**)(self + 0x24) = lbl_80298660;
    fn_801E0DB8(self + 0x10, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 2);
    fn_801E0DB8(self + 0x1a, (void*)fn_8016AD30, 0, 2, 4);
    fn_8016AE2C(self + 0x10);
    *(void**)(self + 0x6c) = lbl_80298BE0;
    fn_801E0DB8(self + 0x2c, (void*)fn_8016AD10, 0, 4, 8);
    fn_8016AFCC(self + 0x28);
    *(u16*)(self + 0x78) = lbl_80301ADE;
    self[0x7a] = 0;
    self[0x7b] = 0;
    self[0x7c] = lbl_80301AD0[0];
    self[0x7d] = lbl_80301AD0[1];
    self[0x7e] = lbl_80301AD0[2];
    self[0x7f] = lbl_80301AD0[3];
    fn_801720B8(self + 0x78);
    *(u32*)(self + 4) = 0;
    *(u16*)(self + 0xc) = 0xffff;
    *(u32*)(self + 0x70) = 0;
    *(u32*)(self + 0x74) = 0;
    *(u32*)(self + 0x84) = 0;
    *(u32*)(self + 8) = 1;
    self[0xe] = 1;
    return self;
}

extern "C" u32* fn_80169B1C(u32* self, short param_2)
{
    if (self != NULL) {
        self[0] = (u32)lbl_80298644;
        u32* p = (u32*)self[0x1c];
        if (p != NULL) {
            VFn_80169B1C** vt = (VFn_80169B1C**)*p;
            vt[0xb8 / 4](p, 1);
        }
        p = (u32*)self[0x1d];
        if (p != NULL) {
            ((VFn_80169B1C**)*p)[0x34 / 4](p, 1);
        }
        fn_8015AB1C((void*)self[0x21]);
        fn_8016B170(self + 10, -1);
        if ((u8*)self + 0x10 != NULL) {
            self[9] = (u32)lbl_80298660;
        }
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" void* fn_80169C60(int stageNum, bool persistent) {
    void* block;
    if (persistent) {
        if (stageNum <= 1) {
            block = __nw__FUl(sizeof(NaviJ2DTevBlock1));
            if (block != nullptr) {
                block = fn_8016B420(block);
            }
            return block;
        }
        if (stageNum == 2) {
            block = __nw__FUl(sizeof(NaviJ2DTevBlock2));
            if (block != nullptr) {
                block = fn_8016C23C((u8*)block);
            }
            return block;
        }
        if (stageNum <= 4) {
            block = __nw__FUl(sizeof(NaviJ2DTevBlock4));
            if (block != nullptr) {
                block = fn_8016D604((u8*)block);
            }
            return block;
        }
        if (stageNum <= 8) {
            block = __nw__FUl(sizeof(NaviJ2DTevBlock8));
            if (block != nullptr) {
                block = fn_8016ED6C((u8*)block);
            }
            return block;
        }
        block = __nw__FUl(sizeof(NaviJ2DTevBlock16));
        if (block != nullptr) {
            block = fn_801705BC((u8*)block);
        }
        return block;
    }
    if (stageNum <= 1) {
        block = __nw__FUli(sizeof(NaviJ2DTevBlock1), -4);
        if (block != nullptr) {
            block = fn_8016B420(block);
        }
        return block;
    }
    if (stageNum == 2) {
        block = __nw__FUli(sizeof(NaviJ2DTevBlock2), -4);
        if (block != nullptr) {
            block = fn_8016C23C((u8*)block);
        }
        return block;
    }
    if (stageNum <= 4) {
        block = __nw__FUli(sizeof(NaviJ2DTevBlock4), -4);
        if (block != nullptr) {
            block = fn_8016D604((u8*)block);
        }
        return block;
    }
    if (stageNum <= 8) {
        block = __nw__FUli(sizeof(NaviJ2DTevBlock8), -4);
        if (block != nullptr) {
            block = fn_8016ED6C((u8*)block);
        }
        return block;
    }
    block = __nw__FUli(sizeof(NaviJ2DTevBlock16), -4);
    if (block != nullptr) {
        block = fn_801705BC((u8*)block);
    }
    return block;
}

extern "C" NaviJ2DIndBlock* fn_80169E14(int stageNum, bool persistent) {
    if (persistent) {
        if (stageNum != 0) {
            return new NaviJ2DIndBlockFullNew;
        } else {
            return new NaviJ2DIndBlockNull;
        }
    }
    if (stageNum != 0) {
        return new (-4) NaviJ2DIndBlockFullNew;
    } else {
        return new (-4) NaviJ2DIndBlockNull;
    }
}

extern "C" void* fn_8015A90C(u32 size);
extern "C" void fn_80169FEC(void* param_1)
{
    u8* p;
    if (*(void**)((u8*)param_1 + 0x84) == nullptr) {
        p = (u8*)fn_8015A90C(0x44);
        if (p != nullptr) {
            *(u32*)(p + 0x0) = 0;
            *(u16*)(p + 0x10) = 0xFFFF;
            *(u32*)(p + 0x4) = 0;
            *(u16*)(p + 0x12) = 0xFFFF;
            *(u16*)(p + 0x14) = 0xFFFF;
            *(u16*)(p + 0x16) = 0xFFFF;
            *(u16*)(p + 0x18) = 0xFFFF;
            *(u16*)(p + 0x1a) = 0xFFFF;
            *(u16*)(p + 0x1c) = 0xFFFF;
            *(u16*)(p + 0x1e) = 0xFFFF;
            *(u16*)(p + 0x20) = 0xFFFF;
            *(u32*)(p + 0x8) = 0;
            *(u16*)(p + 0x22) = 0xFFFF;
            *(u16*)(p + 0x24) = 0xFFFF;
            *(u16*)(p + 0x26) = 0xFFFF;
            *(u16*)(p + 0x28) = 0xFFFF;
            *(u16*)(p + 0x2a) = 0xFFFF;
            *(u16*)(p + 0x2c) = 0xFFFF;
            *(u16*)(p + 0x2e) = 0xFFFF;
            *(u16*)(p + 0x30) = 0xFFFF;
            *(u32*)(p + 0xc) = 0;
            *(u16*)(p + 0x32) = 0xFFFF;
            *(u16*)(p + 0x34) = 0xFFFF;
            *(u16*)(p + 0x36) = 0xFFFF;
            *(u16*)(p + 0x38) = 0xFFFF;
            *(u16*)(p + 0x3a) = 0xFFFF;
            *(u16*)(p + 0x3c) = 0xFFFF;
            *(u16*)(p + 0x3e) = 0xFFFF;
            *(u16*)(p + 0x40) = 0xFFFF;
        }
        *(void**)((u8*)param_1 + 0x84) = p;
    }
}

extern "C" void fn_8016A0B4(J2DMaterial* self, J2DAnmColor* animation) {
    if (animation == nullptr && self->mAnmPtr == nullptr) {
        return;
    }
    self->makeAnmPointer();
    self->mAnmPtr->mColorAnm = animation;
    self->mAnmPtr->mColorIds[0] = 0xFFFF;
    if (animation != nullptr) {
        u16 materialNum = animation->getUpdateMaterialNum();
        u16 index = self->mIndex;
        for (u16 i = 0; i < materialNum; i++) {
            if (index == animation->getUpdateMaterialID(i)) {
                self->mAnmPtr->mColorIds[0] = i;
                return;
            }
        }
    }
}

extern "C" void fn_8016A1F8(J2DMaterial* self, J2DAnmTextureSRTKey* animation) {
    if (animation == nullptr && self->mAnmPtr == nullptr) {
        return;
    }
    self->makeAnmPointer();
    self->mAnmPtr->mSRTAnm = animation;
    for (int i = 0; i < 8; i++) {
        self->mAnmPtr->mSRTIds[i] = 0xFFFF;
    }
    if (animation != nullptr) {
        u16 materialNum = animation->getUpdateMaterialNum();
        u16 index = self->mIndex;
        int entry;
        for (u16 i = 0; i < materialNum; i++) {
            entry = i;
            if (index == animation->getUpdateMaterialID(i)) {
                self->mAnmPtr->mSRTIds[animation->getUpdateTexMtxID(entry)] = i;
            }
        }
    }
}

extern "C" void fn_8016A39C(J2DMaterial* self, J2DAnmTexPattern* animation) {
    if (animation == nullptr && self->mAnmPtr == nullptr) {
        return;
    }
    self->makeAnmPointer();
    self->mAnmPtr->mPatternAnm = animation;
    for (int i = 0; i < 8; i++) {
        self->mAnmPtr->mPatternIds[i] = 0xFFFF;
    }
    if (animation != nullptr) {
        struct TableEntry {
            u16 mMaxFrame;
            u16 mOffset;
            u8 mTexIndex;
            u8 pad[3];
        };
        u16 materialNum = animation->getUpdateMaterialNum();
        u16 index = self->mIndex;
        TableEntry* table = (TableEntry*)animation->getAnmTable();
        int entry;
        for (u16 i = 0; i < materialNum; i++) {
            entry = i;
            if (index == animation->getUpdateMaterialID(i)) {
                self->mAnmPtr->mPatternIds[table[entry].mTexIndex] = i;
            }
        }
    }
}

extern "C" void fn_8016A530(J2DMaterial* self, J2DAnmTevRegKey* animation) {
    if (animation || self->mAnmPtr) {
        self->makeAnmPointer();
        self->mAnmPtr->mTevAnm = animation;
        for (int i = 0; i < 4; i++) {
            self->mAnmPtr->mTevCRegIds[i] = 0xFFFF;
        }

        if (animation) {
            u16 cCount = animation->getCRegUpdateMaterialNum();
            u16 cIndex = self->mIndex;
            for (u16 i = 0; i < cCount; i++) {
                if (cIndex == animation->getCRegUpdateMaterialID(i)) {
                    self->mAnmPtr->mTevCRegIds[animation->getAnmCRegKeyTable()[i]._18[0]] = i;
                }
            }
        }

        for (int i = 0; i < 4; i++) {
            self->mAnmPtr->mTevKRegIds[i] = 0xFFFF;
        }

        if (animation) {
            u16 kCount = animation->getKRegUpdateMaterialNum();
            u16 kIndex = self->mIndex;
            for (u16 i = 0; i < kCount; i++) {
                if (kIndex == animation->getKRegUpdateMaterialID(i)) {
                    self->mAnmPtr->mTevKRegIds[animation->getAnmKRegKeyTable()[i]._18[0]] = i;
                }
            }
        }
    }
}

extern "C" void* fn_8016ABEC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80298600;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80298B14[];
extern "C" void* fn_8016AC34(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80298B14;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8016AC7C(void)
{
}

extern "C" void fn_8016AC80(void)
{
}

extern "C" void fn_8016AC84(void)
{
}

extern "C" void fn_8016AC88(void)
{
}

extern "C" void fn_8016AC8C(void)
{
}

extern "C" void fn_8016AC90(void)
{
}

extern "C" u32 fn_8016AC94(void) {
    return 0x49424C4E;
}

extern void* lbl_802985C8[];
extern void* lbl_80298600[];
extern "C" void* fn_8016ACA0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802985C8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80298600;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8016ACFC(void) {
}

extern "C" void fn_8016AD00(void) {
}

extern "C" void fn_8016AD04() {}

extern "C" void fn_8016AD08() {}

extern "C" void fn_8016AD0C() {}

extern const u8 lbl_80202218[32];
extern "C" void fn_8016AD10(u8* p) {
    p[0] = lbl_80202218[0];
    p[1] = lbl_80202218[1];
    p[2] = lbl_80202218[2];
}

extern "C" void* fn_8016AD40(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern u8 lbl_80301AC0[2];
extern "C" void fn_8016AD7C(u8* p) {
    p[0] = lbl_80301AC0[0];
    p[1] = lbl_80301AC0[1];
}

extern "C" void* fn_8016AD94(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern u8 lbl_80301AB4[2];
extern "C" void fn_8016AE10(u8* p) {
    p[0] = lbl_80301AB4[0];
    p[1] = lbl_80301AB4[1];
}

extern "C" void fn_8016AE28(void) {
}

extern "C" void fn_801DCBB0(s32, s32*);
extern "C" void fn_801DCCA0(u8);
extern "C" void fn_801DCCDC(s32, s32, s32, s32, s32, s32, s32);
extern "C" void fn_801DBAE4(u8);
extern "C" s32 lbl_80202298[4];
extern "C" void fn_8016AED8(void* arg0) {
    u8* self = (u8*)arg0;
    s32 sp8;
    s32 spC[4];
    u16* q;
    u32* r31;
    s32 i;
    s32 j;
    s32* r30;

    i = 0;
    r31 = (u32*)arg0;
    do {
        sp8 = *r31;
        fn_801DCBB0(i + 4, &sp8);
        i++;
        r31++;
    } while (i < 2);
    fn_801DCCA0(self[8]);
    q = (u16*)arg0;
    r30 = spC;
    j = 0;
    spC[0] = lbl_80202298[0];
    spC[1] = lbl_80202298[1];
    spC[2] = lbl_80202298[2];
    spC[3] = lbl_80202298[3];
    while (j < (s32)(self[8] * 2)) {
        fn_801DCCDC(*r30, 0, 0, q[5] & 1, 0, 0, 2);
        q++;
        r30++;
        j++;
    }
    fn_801DBAE4(self[0x12]);
}

extern "C" void fn_8016AFCC(void* p) {
    Blk_8016AFCC* b = (Blk_8016AFCC*)p;
    b->w0 = 0;
    for (int i = 0; i < 8; i++) {
        b->s[i].c = *(RGB8_8017261C*)lbl_80202218;
    }
    for (int i = 0; i < 8; i++) {
        b->tail[i] = 0;
    }
}

extern "C" void fn_80169510(J2DTexMtx*);
extern "C" void fn_8016B200(J2DTexGenBlock* self, u32 index, J2DTexMtx& mtx) {
    if (self->mTexMtxes[index] == nullptr) {
        self->mTexMtxes[index] = new J2DTexMtx(mtx.getTexMtxInfo());
        if (self->mTexMtxes[index] == nullptr) {
            return;
        }
    } else {
        self->mTexMtxes[index]->setTexMtxInfo(mtx.getTexMtxInfo());
    }
    fn_80169510(self->mTexMtxes[index]);
}

extern "C" int fn_8016B410()
{
	return 0;
}

extern "C" void fn_80177728(void* self, f32* rect);
extern "C" void* fn_80178494(void* self);
extern "C" void fn_80177C20(void* self, f32 c);
extern "C" int fn_8016B418()
{
	return 0;
}

extern "C" void* fn_8016B420(void* self) {
    u8* p = (u8*)self;
    *(void**)p = lbl_80298B14;
    *(void**)p = lbl_80298A58;
    fn_801E0DB8(p + 0x8, (void*)&fn_80172444, nullptr, 4, 1);
    fn_801E0DB8(p + 0xc, (void*)&fn_80172464, nullptr, 8, 4);
    fn_801E0DB8(p + 0x2c, (void*)&fn_801721FC, nullptr, 8, 1);
    fn_801E0DB8(p + 0x34, (void*)&__ct__Q28JUtility6TColorFv, nullptr, 4, 4);
    fn_801E0DB8(p + 0x46, (void*)&fn_801721F0, nullptr, 1, 4);
    fn_801E0DB8(p + 0x4c, (void*)&fn_8017215C, nullptr, 4, 1);
    *(u32*)(p + 0x50) = 0;
    *(u8*)(p + 0x5c) = 0;
    ((VObj_80174F08*)self)->vf0();
    return self;
}

#pragma opt_common_subs off
extern "C" void fn_8016B5E4(J2DTevBlock1* p) {
    extern const J2DTevOrderInfo lbl_80301AB0;
    extern const GXColorS10 lbl_80301AB8;
    extern const GXColor lbl_80301AC4;
    extern J2DTevSwapModeTableInfo lbl_80301ACC;
    extern const J2DIndTevStageInfo lbl_8020228C;
    p->mTexIndices[0] = 0xffff;
    p->mFontNo = 0xffff;
    p->mOrders[0].setTevOrderInfo(lbl_80301AB0);
    for (int i = 0; i < 4; i++)
        p->mColors[i] = lbl_80301AB8;
    p->mStages[0].setStageNo(0);
    for (int i = 0; i < 4; i++)
        p->mKColors[i] = lbl_80301AC4;
    p->mKColorSels[0] = 255;
    p->mKAlphaSels[0] = 255;
    for (int i = 0; i < 4; i++)
        p->mSwapModeTables[i].setTevSwapModeTableInfo(lbl_80301ACC);
    p->mIndStages[0].setIndTevStageInfo(lbl_8020228C);
    p->mPalettes[0] = nullptr;
    p->mFont = nullptr;
}
#pragma opt_common_subs reset
extern "C" void* __nw__FUl(u32);
extern "C" void fn_80118C44(void*, const void*, u8);
extern "C" void fn_80118DF0(void*, const void*, void*);
extern "C" bool fn_8016B918(u8* self, u32 id, const void* timg, void* tlut) {
    if (id != 0 || timg == nullptr) {
        return false;
    }

    u8* tex = *(u8**)(self + 0x50);
    if (tex != nullptr && *(void**)(tex + 0x20) != nullptr) {
        return false;
    }

    if (tex == nullptr) {
        u8* p = (u8*)__nw__FUl(0x40);
        if (p != nullptr) {
            *(void**)(p + 0x28) = nullptr;
            fn_80118C44(p, timg, 0);
            p[0x3b] &= 2;
        }
        *(u8**)(self + 0x50) = p;
        if (*(u8**)(self + 0x50) == nullptr) {
            return false;
        }
        if (tlut != nullptr) {
            fn_80118DF0(*(u8**)(self + 0x50), timg, tlut);
        }
    } else if (tlut == nullptr) {
        fn_80118C44(tex, timg, 0);
    } else {
        fn_80118DF0(tex, timg, tlut);
    }

    self[0x5c] = (self[0x5c] & 0x80) | 1;
    *(void**)(self + 0x54) = nullptr;
    *(u16*)(self + 4) = 0xFFFF;
    return true;
}

extern "C" bool fn_8016BAF4(u8* self, u32 id, const void* timg) {
    if (id != 0) return false;
    u8*& tex = *(u8**)(self + 0x50);
    if (!tex) {
        if (timg) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, 0);
                p[0x3b] &= 2;
            }
            tex = p;
            if (!tex) return false;
            self[0x5c] = (self[0x5c] & 0x80) | 1;
        } else {
            self[0x5c] &= 0x80;
        }
    } else if (self[0x5c] & 1) {
        if (timg) {
            fn_80118C44(tex, timg, 0);
        } else {
            fn_80118BD0(tex, 1);
            tex = nullptr;
            self[0x5c] &= 0x80;
        }
    } else {
        tex = nullptr;
        if (timg) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, 0);
                p[0x3b] &= 2;
            }
            tex = p;
            if (!tex) return false;
            self[0x5c] = (self[0x5c] & 0x80) | 1;
        }
    }
    fn_8015AB1C(*(void**)(self + 0x54));
    *(void**)(self + 0x54) = nullptr;
    *(u16*)(self + 4) = 0xFFFF;
    return true;
}

extern "C" void fn_80118BD0(void*, int);
extern "C" int fn_8016BC8C(u8* p, void* a, void* b)
{
    if (a != 0) {
        return 0;
    }
    if (p[0x5c] & 1) {
        fn_80118BD0(*(void**)(p + 0x50), 1);
    }
    *(void**)(p + 0x50) = b;
    p[0x5c] &= 0x80;
    fn_8015AB1C(*(void**)(p + 0x54));
    *(void**)(p + 0x54) = 0;
    *(u16*)(p + 4) = 0xffff;
    return 1;
}

extern "C" int fn_8016BD18(u8* p, u32 a)
{
    if (a >= 1) {
        return 0;
    }
    if (p[0x5c] & 1) {
        fn_80118BD0(*(void**)(p + 0x50), 1);
    }
    *(void**)(p + 0x50) = 0;
    p[0x5c] &= 0x80;
    fn_8015AB1C(*(void**)(p + 0x54));
    *(u16*)(p + 4) = 0xffff;
    return 1;
}

extern "C" void* fn_8015A90C(u32);
extern "C" void* fn_80119904(void*, void*, int);
extern "C" int fn_8016BD94(u8* p, void* src)
{
    void* obj;
    DtorVObj_80166424* old;
    if (src == 0) {
        return 0;
    }
    obj = fn_8015A90C(0x70);
    if (obj != 0) {
        obj = fn_80119904(obj, src, 0);
    }
    if (obj == 0) {
        return 0;
    }
    if (p[0x5c] & 0x80) {
        old = *(DtorVObj_80166424**)(p + 0x58);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0x58) = obj;
    p[0x5c] = (p[0x5c] & 0x7f) | 0x80;
    return 1;
}

extern "C" int fn_8016BE50(u8* p, void* obj)
{
    DtorVObj_80166424* old;
    if (obj == 0) {
        return 0;
    }
    if (p[0x5c] & 0x80) {
        old = *(DtorVObj_80166424**)(p + 0x58);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0x58) = obj;
    p[0x5c] &= 0x7f;
    return 1;
}

extern "C" void fn_80119240(void* p, u32 a, u32 b);
extern "C" void fn_80118F5C(void* a, void* b);
extern "C" s32 fn_8016BED0(u8* self, u32 a, u32 c)
{
    if (a != 0) {
        return 0;
    }
    if (c != 0) {
        if (*(void**)(self + 0x54) == nullptr) {
            void* p = fn_8015A90C(0x18);
            if (p != nullptr) {
                fn_80119240(p, 0, c);
            }
            *(void**)(self + 0x54) = p;
            if (*(void**)(self + 0x54) == nullptr) {
                return 0;
            }
        } else {
            fn_80119240(*(void**)(self + 0x54), 0, c);
        }
        if (*(void**)(self + 0x50) != nullptr) {
            fn_80118F5C(*(void**)(self + 0x50), *(void**)(self + 0x54));
        }
    } else {
        fn_8015AB1C(*(void**)(self + 0x54));
        *(void**)(self + 0x54) = nullptr;
    }
    return 1;
}

extern "C" void fn_8016BF98(u8* p)
{
    p[0x5c] &= 0x80;
}

extern "C" void fn_80169898(void*, u8);
extern "C" void fn_8016BFA8(J2DTevBlock1* self)
{
    self->loadTexture(GX_TEXMAP0, 0);
    GXSetTevOrder(GX_TEVSTAGE0, self->mOrders[0].getTexCoord(), self->mOrders[0].getTexMap(), self->mOrders[0].getColor());

    for (int i = 0; i < 4; i++) {
        GXSetTevColorS10(i != 3 ? GXTevRegID(i + 1) : GX_TEVPREV, self->mColors[i]);
    }

    GXSetNumTevStages(1);
    GXSetTevColorIn(GX_TEVSTAGE0, GXTevColorArg(self->mStages[0].getColorA()), GXTevColorArg(self->mStages[0].getColorB()),
                    GXTevColorArg(self->mStages[0].getColorC()), GXTevColorArg(self->mStages[0].getColorD()));
    GXSetTevAlphaIn(GX_TEVSTAGE0, GXTevAlphaArg(self->mStages[0].getAlphaA()), GXTevAlphaArg(self->mStages[0].getAlphaB()),
                    GXTevAlphaArg(self->mStages[0].getAlphaC()), GXTevAlphaArg(self->mStages[0].getAlphaD()));
    GXSetTevColorOp(GX_TEVSTAGE0, GXTevOp(self->mStages[0].getCOp()), GXTevBias(self->mStages[0].getCBias()), GXTevScale(self->mStages[0].getCScale()),
                    self->mStages[0].getCClamp(), GXTevRegID(self->mStages[0].getCReg()));
    GXSetTevAlphaOp(GX_TEVSTAGE0, (GXTevOp)self->mStages[0].getAOp(), GXTevBias(self->mStages[0].getABias()), GXTevScale(self->mStages[0].getAScale()),
                    self->mStages[0].getAClamp(), GXTevRegID(self->mStages[0].getAReg()));
    GXSetTevKColorSel(GX_TEVSTAGE0, self->mKColorSels[0] != 0xff ? GXTevKColorSel(self->mKColorSels[0]) : GX_TEV_KCSEL_1);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, self->mKAlphaSels[0] != 0xff ? GXTevKAlphaSel(self->mKAlphaSels[0]) : GX_TEV_KASEL_1);
    for (int i = 0; i < 4; i++) {
        GXSetTevKColor(GXTevKColorID(i), self->mKColors[i]);
    }
    GXSetTevSwapMode(GX_TEVSTAGE0, GXTevSwapSel(self->mStages[0].getRasSel()), GXTevSwapSel(self->mStages[0].getTexSel()));
    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable(GXTevSwapSel(i), GXTevColorChan(self->mSwapModeTables[i].getR()), GXTevColorChan(self->mSwapModeTables[i].getG()),
                              GXTevColorChan(self->mSwapModeTables[i].getB()), GXTevColorChan(self->mSwapModeTables[i].getA()));
    }
    fn_80169898(self->mIndStages, 0);
}

extern "C" void fn_801191F0(void*);
extern "C" void fn_8016C1F4(u8* p, int unused, u32 idx)
{
    u8* obj;
    if (idx != 0) {
        return;
    }
    obj = ((u8**)(p + 0x50))[idx];
    if (obj != 0 && *(void**)(obj + 0x20) != 0) {
        fn_801191F0(obj);
    }
}

extern "C" void* fn_8016C23C(u8* self) {
    struct Obj {
        virtual void initialize();
    };
    *(void**)self = lbl_80298B14;
    *(void**)self = lbl_80298980;
    fn_801E0DB8(self + 0xa, (void*)fn_80172444, 0, 4, 2);
    fn_801E0DB8(self + 0x12, (void*)fn_80172464, 0, 8, 4);
    fn_801E0DB8(self + 0x33, (void*)fn_801721FC, 0, 8, 2);
    fn_801E0DB8(self + 0x44, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 4);
    fn_801E0DB8(self + 0x58, (void*)fn_801721F0, 0, 1, 4);
    fn_801E0DB8(self + 0x5c, (void*)fn_8017215C, 0, 4, 2);
    *(u32*)(self + 0x64) = 0;
    *(u32*)(self + 0x68) = 0;
    *(u8*)(self + 0x78) = 0;
    ((Obj*)self)->initialize();
    return self;
}

extern "C" void* lbl_80298980[];
extern "C" void* lbl_80298B14[];
extern "C" void* fn_8016C34C(void* self, s16 param_2) {
    if (self != nullptr) {
        *(void**)self = lbl_80298980;
        if (*((u8*)self + 0x78) & 1) {
            fn_80118BD0(*(void**)((u8*)self + 0x64), 1);
        }
        if (*((u8*)self + 0x78) & 2) {
            fn_80118BD0(*(void**)((u8*)self + 0x68), 1);
        }
        fn_8015AB1C(*(void**)((u8*)self + 0x6c));
        fn_8015AB1C(*(void**)((u8*)self + 0x70));
        if (*((u8*)self + 0x78) & 0x80) {
            VObj_8016C34C* obj = *(VObj_8016C34C**)((u8*)self + 0x74);
            if (obj != nullptr) {
                obj->v0(1);
            }
        }
        if (self != nullptr) {
            *(void**)self = lbl_80298B14;
        }
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

#pragma opt_common_subs off
extern "C" void fn_8016C424(J2DTevBlock2* p) {
    extern const J2DTevOrderInfo lbl_80301AB0;
    extern const GXColorS10 lbl_80301AB8;
    extern const GXColor lbl_80301AC4;
    extern J2DTevSwapModeTableInfo lbl_80301ACC;
    extern const J2DIndTevStageInfo lbl_8020228C;
    for (u32 i = 0; i < 2; i++)
        p->mTexIndices[i] = 0xffff;
    p->mFontNo = 0xffff;
    for (u32 i = 0; i < 2; i++)
        p->mOrders[i].setTevOrderInfo(lbl_80301AB0);
    for (u32 i = 0; i < 4; i++)
        p->mColors[i] = lbl_80301AB8;
    p->mStageNum = 1;
    for (u32 i = 0; i < 2; i++)
        p->mStages[i].setStageNo(i);
    for (u32 i = 0; i < 4; i++)
        p->mKColors[i] = lbl_80301AC4;
    for (u32 i = 0; i < 2; i++)
        p->mKColorSels[i] = 255;
    for (u32 i = 0; i < 2; i++)
        p->mKAlphaSels[i] = 255;
    p->mSwapModeTables[0].setTevSwapModeTableInfo(lbl_80301ACC);
    p->mSwapModeTables[1].setTevSwapModeTableInfo(lbl_80301ACC);
    p->mSwapModeTables[2].setTevSwapModeTableInfo(lbl_80301ACC);
    p->mSwapModeTables[3].setTevSwapModeTableInfo(lbl_80301ACC);
    p->mIndStages[0].setIndTevStageInfo(lbl_8020228C);
    p->mIndStages[1].setIndTevStageInfo(lbl_8020228C);
    for (u32 i = 0; i < 2; i++)
        p->mPalettes[i] = nullptr;
    p->mFont = nullptr;
}
#pragma opt_common_subs reset

extern "C" s32 fn_8016C774(void* self, u8 count) {
    u8 i = 0;
    while (i < count) {
        if (i >= 2) {
            return 0;
        }
        u32 off = i * 4 + 0x64;
        if (*(void**)((u8*)self + off) == nullptr) {
            void* p = fn_8015A90C(0x40);
            if (p != nullptr) {
                *(u8*)((u8*)p + 0x3b) = *(u8*)((u8*)p + 0x3b) & 2;
                *(u32*)((u8*)p + 0x28) = 0;
                *(u32*)((u8*)p + 0x20) = 0;
            }
            *(void**)((u8*)self + off) = p;
            if (*(void**)((u8*)self + off) == nullptr) {
                return 0;
            }
        }
        *(u8*)((u8*)self + 0x78) = *(u8*)((u8*)self + 0x78) | (1 << i);
        i++;
    }
    return 1;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" bool fn_8016C854(NaviJ2DTevBlock2* self, u32 id, const void* timg, void* palette) {
    struct LocalTex : NaviJUTTexture {
        LocalTex(const void* img, u8 lut) {
            embPalette = nullptr;
            fn_80118C44(this, img, lut);
            flags &= 2;
        }
    };

    if (id >= 2 || timg == nullptr) {
        return false;
    }

    u8 texNo = 0;
    for (; texNo < 2; texNo++) {
        if (self->textures[texNo] == nullptr || self->textures[texNo]->texInfo == nullptr) {
            break;
        }
    }

    if (texNo < id) {
        return false;
    }

    if (texNo == 2) {
        return false;
    }

    u8 tlut = 0;
    if (((const u8*)timg)[8] != 0 && palette == nullptr) {
        NaviJUTTexture* tex0 = self->textures[0];
        if (tex0 != nullptr && tex0->texInfo != nullptr && ((const u8*)tex0->texInfo)[8] != 0) {
            if ((int)tex0->tlut == 0 || (int)tex0->tlut == 0x10) {
                tlut = 1;
            }
        }
    }

    if (self->textures[texNo] == nullptr) {
        NaviJUTTexture* tex = new LocalTex(timg, tlut);
        if (tex == nullptr) {
            return false;
        }
        if (palette != nullptr) {
            fn_80118DF0(tex, timg, palette);
        }
        if (id == 0) {
            self->textures[1] = self->textures[0];
            self->palettes[1] = self->palettes[0];
            self->texNo[1] = self->texNo[0];
        }
        self->textures[id] = tex;
        ((NaviJ2DTevBlock*)self)->shiftDeleteFlag(id, true);
        self->ownedFlags |= NAVI_J2D_OWNS_TEXTURE(id);
    } else {
        NaviJUTTexture* tex = self->textures[texNo];
        if (palette == nullptr) {
            fn_80118C44(tex, timg, tlut);
        } else {
            fn_80118DF0(tex, timg, palette);
        }
        bool owned[2];
        owned[0] = (self->ownedFlags & 1) != 0;
        owned[1] = (self->ownedFlags & 2) != 0;
        if (id == 0 && texNo == 1) {
            owned[1] = owned[0];
            self->textures[1] = self->textures[0];
            self->palettes[1] = self->palettes[0];
            self->texNo[1] = self->texNo[0];
        }
        self->textures[id] = tex;
        self->ownedFlags &= NAVI_J2D_OWNS_FONT;
        for (u8 i = 0; i < 2; i++) {
            if (owned[i]) {
                self->ownedFlags |= NAVI_J2D_OWNS_TEXTURE(i);
            }
        }
        self->ownedFlags |= NAVI_J2D_OWNS_TEXTURE(id);
    }

    self->palettes[id] = nullptr;
    self->texNo[id] = NAVI_J2D_TEX_NO_NONE;
    return true;
}
#pragma pop

#pragma use_lmw_stmw off
extern "C" bool fn_8016CB28(NaviJ2DTevBlock2* self, u32 id, NaviJUTTexture* tex)
{
    if (id >= 2 || tex == nullptr) {
        return false;
    }

    u8 texNo = 0;
    for (; texNo < 2; texNo++) {
        if (self->textures[texNo] == nullptr || self->textures[texNo]->texInfo == nullptr) {
            break;
        }
    }

    if (texNo < id) {
        return false;
    }

    if (texNo == 2) {
        return false;
    }

    if (self->textures[1] != nullptr && self->textures[1]->texInfo == nullptr) {
        if (self->ownedFlags & NAVI_J2D_OWNS_TEXTURE(1)) {
            fn_80118BD0(self->textures[1], 1);
        }

        self->ownedFlags &= ~NAVI_J2D_OWNS_TEXTURE(1);
    }

    if (id == 0) {
        self->textures[1] = self->textures[0];
        self->palettes[1] = self->palettes[0];
        self->texNo[1] = self->texNo[0];
    }

    self->textures[id] = tex;
    self->palettes[id] = nullptr;
    self->texNo[id] = NAVI_J2D_TEX_NO_NONE;
    ((NaviJ2DTevBlock*)self)->shiftDeleteFlag(id, true);
    self->ownedFlags &= ~NAVI_J2D_OWNS_TEXTURE(id);
    return true;
}

extern "C" bool fn_8016CC90(u8* self, u32 id, const void* timg) {
    if (id >= 2) return false;
    u8 slot = 0;
    if (timg && ((const u8*)timg)[8]) {
        u8* other = ((u8**)(self + 0x64))[!id];
        if (other && *(u8**)(other + 0x20) && (*(u8**)(other + 0x20))[8]) {
            int base = 0;
            int name = other[0x3a];
            if (name >= 16) base = 16;
            if ((u8)(name - base) == 0) slot = 1;
        }
    }
    if (!((u8**)(self + 0x64))[id]) {
        if (timg) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, slot);
                p[0x3b] &= 2;
            }
            ((u8**)(self + 0x64))[id] = p;
            if (!((u8**)(self + 0x64))[id]) return false;
            self[0x78] |= 1 << id;
        } else {
            self[0x78] &= ~(1 << id);
        }
    } else if (self[0x78] & (1 << id)) {
        if (timg) {
            fn_80118C44(((u8**)(self + 0x64))[id], timg, slot);
        } else {
            fn_80118BD0(((u8**)(self + 0x64))[id], 1);
            ((u8**)(self + 0x64))[id] = nullptr;
            self[0x78] &= ~(1 << id);
        }
    } else {
        ((u8**)(self + 0x64))[id] = nullptr;
        if (timg) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, 0);
                p[0x3b] &= 2;
            }
            ((u8**)(self + 0x64))[id] = p;
            if (!((u8**)(self + 0x64))[id]) return false;
            self[0x78] |= 1 << id;
        }
    }
    fn_8015AB1C(((void**)(self + 0x6c))[id]);
    ((void**)(self + 0x6c))[id] = nullptr;
    ((u16*)(self + 4))[id] = 0xFFFF;
    return true;
}

#pragma use_lmw_stmw off
extern "C" int fn_8016CEB4(u8* p, u32 idx, void* val)
{
    int mask;
    if (idx >= 2) {
        return 0;
    }
    if (p[0x78] & (mask = 1 << idx)) {
        fn_80118BD0(((void**)(p + 0x64))[idx], 1);
    }
    ((void**)(p + 0x64))[idx] = val;
    p[0x78] &= ~mask;
    fn_8015AB1C(((void**)(p + 0x6c))[idx]);
    ((void**)(p + 0x6c))[idx] = 0;
    ((u16*)(p + 4))[idx] = 0xFFFF;
    return 1;
}

extern "C" int fn_8016CF64(u8* p, u32 idx) {
    if (idx >= 2) {
        return 0;
    }
    if (p[0x78] & (1 << idx)) {
        fn_80118BD0(((void**)(p + 0x64))[idx], 1);
    }
    fn_8015AB1C(((void**)(p + 0x6c))[idx]);
    if (idx == 0) {
        *(void**)(p + 0x64) = *(void**)(p + 0x68);
        *(void**)(p + 0x6c) = *(void**)(p + 0x70);
        *(u16*)(p + 4) = *(u16*)(p + 6);
    }
    *(void**)(p + 0x68) = 0;
    *(void**)(p + 0x70) = 0;
    *(u16*)(p + 6) = 0xFFFF;
    ((VObj_8016CF64*)p)->vf41((u8)idx, 0);
    return 1;
}

#pragma use_lmw_stmw reset

extern "C" int fn_8016D038(u8* p, void* src)
{
    void* obj;
    DtorVObj_80166424* old;
    if (src == 0) {
        return 0;
    }
    obj = fn_8015A90C(0x70);
    if (obj != 0) {
        obj = fn_80119904(obj, src, 0);
    }
    if (obj == 0) {
        return 0;
    }
    if (p[0x78] & 0x80) {
        old = *(DtorVObj_80166424**)(p + 0x74);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0x74) = obj;
    p[0x78] = (p[0x78] & 0x7f) | 0x80;
    return 1;
}

extern "C" int fn_8016D0F4(u8* p, void* obj)
{
    DtorVObj_80166424* old;
    if (obj == 0) {
        return 0;
    }
    if (p[0x78] & 0x80) {
        old = *(DtorVObj_80166424**)(p + 0x74);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0x74) = obj;
    p[0x78] &= 0x7f;
    return 1;
}

#pragma use_lmw_stmw off
extern "C" s32 fn_8016D174(u8* self, u32 a, u32 c)
{
    u8* base = self;
    u32 idx = a;
    u32 flag = c;

    if (idx >= 2) {
        return 0;
    }
    if (flag != 0) {
        if (*(void**)(base + idx * 4 + 0x6c) == nullptr) {
            void* p = fn_8015A90C(0x18);
            if (p != nullptr) {
                fn_80119240(p, idx, flag);
            }
            *(void**)(base + idx * 4 + 0x6c) = p;
            if (*(void**)(base + idx * 4 + 0x6c) == nullptr) {
                return 0;
            }
        } else {
            fn_80119240(*(void**)(base + idx * 4 + 0x6c), 0, flag);
        }
        if (*(void**)(base + idx * 4 + 0x64) != nullptr) {
            fn_80118F5C(*(void**)(base + idx * 4 + 0x64), *(void**)(base + idx * 4 + 0x6c));
        }
    } else {
        fn_8015AB1C(*(void**)(base + idx * 4 + 0x6c));
        *(void**)(base + idx * 4 + 0x6c) = nullptr;
    }
    return 1;
}
#pragma use_lmw_stmw reset
extern "C" void fn_8016D24C(u8* p, u8 n, u8 flag)
{
    u8 top = p[0x78] & 0x80;
    p[0x78] &= 0x7f;
    if (flag) {
        int mask = (1 << n) - 1;
        p[0x78] = (p[0x78] & mask) | ((p[0x78] & ~mask) << 1);
    } else {
        p[0x78] = (p[0x78] & ((1 << n) - 1)) | ((int)(p[0x78] & ~((1 << (n + 1)) - 1)) >> 1);
    }
    p[0x78] |= top;
}

extern "C" void fn_8016D2D4(J2DTevBlock2* self)
{
    for (int i = 0; i < 2; i++) {
        self->loadTexture(GXTexMapID(i), i);
    }

    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevOrder(GXTevStageID(i), self->mOrders[i].getTexCoord(), self->mOrders[i].getTexMap(), self->mOrders[i].getColor());
    }

    for (int i = 0; i < 4; i++) {
        GXSetTevColorS10(i != 3 ? GXTevRegID(i + 1) : GX_TEVPREV, self->mColors[i]);
    }

    GXSetNumTevStages(self->mStageNum);
    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevColorIn(GXTevStageID(i), GXTevColorArg(self->mStages[i].getColorA()), GXTevColorArg(self->mStages[i].getColorB()),
                        GXTevColorArg(self->mStages[i].getColorC()), GXTevColorArg(self->mStages[i].getColorD()));
        GXSetTevAlphaIn(GXTevStageID(i), GXTevAlphaArg(self->mStages[i].getAlphaA()), GXTevAlphaArg(self->mStages[i].getAlphaB()),
                        GXTevAlphaArg(self->mStages[i].getAlphaC()), GXTevAlphaArg(self->mStages[i].getAlphaD()));
        GXSetTevColorOp(GXTevStageID(i), GXTevOp(self->mStages[i].getCOp()), GXTevBias(self->mStages[i].getCBias()),
                        GXTevScale(self->mStages[i].getCScale()), self->mStages[i].getCClamp(), GXTevRegID(self->mStages[i].getCReg()));
        GXSetTevAlphaOp(GXTevStageID(i), (GXTevOp)self->mStages[i].getAOp(), GXTevBias(self->mStages[i].getABias()),
                        GXTevScale(self->mStages[i].getAScale()), self->mStages[i].getAClamp(), GXTevRegID(self->mStages[i].getAReg()));
        GXSetTevKColorSel(GXTevStageID(i), self->mKColorSels[i] != 0xff ? GXTevKColorSel(self->mKColorSels[i]) : GX_TEV_KCSEL_1);
        GXSetTevKAlphaSel(GXTevStageID(i), self->mKAlphaSels[i] != 0xff ? GXTevKAlphaSel(self->mKAlphaSels[i]) : GX_TEV_KASEL_1);
    }
    for (int i = 0; i < 4; i++) {
        GXSetTevKColor(GXTevKColorID(i), self->mKColors[i]);
    }
    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevSwapMode(GXTevStageID(i), GXTevSwapSel(self->mStages[i].getRasSel()), GXTevSwapSel(self->mStages[i].getTexSel()));
    }
    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable(GXTevSwapSel(i), GXTevColorChan(self->mSwapModeTables[i].getR()), GXTevColorChan(self->mSwapModeTables[i].getG()),
                              GXTevColorChan(self->mSwapModeTables[i].getB()), GXTevColorChan(self->mSwapModeTables[i].getA()));
    }
    for (u8 i = 0; i < self->mStageNum; i++) {
        fn_80169898(&self->mIndStages[i], i);
    }
}

extern "C" void fn_8016D5BC(u8* p, int unused, u32 idx)
{
    u8* obj;
    if (idx >= 2) {
        return;
    }
    obj = ((u8**)(p + 0x64))[idx];
    if (obj != 0 && *(void**)(obj + 0x20) != 0) {
        fn_801191F0(obj);
    }
}

extern "C" void* fn_8016D604(u8* self) {
    struct Obj {
        virtual void initialize();
    };
    *(void**)self = lbl_80298B14;
    *(void**)self = lbl_802988A8;
    fn_801E0DB8(self + 0xe, (void*)fn_80172444, 0, 4, 4);
    fn_801E0DB8(self + 0x1e, (void*)fn_80172464, 0, 8, 4);
    fn_801E0DB8(self + 0x3f, (void*)fn_801721FC, 0, 8, 4);
    fn_801E0DB8(self + 0x60, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 4);
    fn_801E0DB8(self + 0x78, (void*)fn_801721F0, 0, 1, 4);
    fn_801E0DB8(self + 0x7c, (void*)fn_8017215C, 0, 4, 4);
    *(u32*)(self + 0x8c) = 0;
    *(u32*)(self + 0x90) = 0;
    *(u32*)(self + 0x94) = 0;
    *(u32*)(self + 0x98) = 0;
    *(u8*)(self + 0xb0) = 0;
    ((Obj*)self)->initialize();
    return self;
}

extern "C" void* fn_8016D71C(void* param_1, s16 param_2) {
    s32 i;
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_802988A8;
        for (i = 0; i < 4; i++) {
            if (*((u8*)param_1 + 0xb0) & (1 << i)) {
                fn_80118BD0(((void**)param_1)[0x8c / 4 + i], 1);
            }
            fn_8015AB1C(((void**)param_1)[0x9c / 4 + i]);
        }
        if (*((u8*)param_1 + 0xb0) & 0x80) {
            void* obj = ((void**)param_1)[0xac / 4];
            if (obj != nullptr) {
                void** vt = *(void***)obj;
                ((void (*)(void*, int))vt[2])(obj, 1);
            }
        }
        *(void**)param_1 = (void*)lbl_80298B14;
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" BOOL fn_8016DBC8(void* self, u8 count) {
    struct S {
        u8 pad[0x8c];
        void* slots[4];
        u8 pad2[0xb0 - 0x9c];
        u8 mask;
    };
    S* s = (S*)self;
    for (u8 i = 0; i < count; i++) {
        if (i >= 4) {
            return FALSE;
        }
        if (s->slots[i] == nullptr) {
            u8* p = (u8*)fn_8015A90C(0x40);
            if (p != nullptr) {
                p[0x3b] &= 2;
                *(u32*)(p + 0x28) = 0;
                *(u32*)(p + 0x20) = 0;
            }
            s->slots[i] = p;
            if (s->slots[i] == nullptr) {
                return FALSE;
            }
            s->mask |= 1 << i;
        }
    }
    return TRUE;
}

extern "C" bool fn_8016E05C(NaviJ2DTevBlock4* self, u32 id, NaviJUTTexture* tex)
{
    if (id >= 4 || tex == nullptr) {
        return false;
    }

    u8 texNo = 0;
    for (; texNo < 4; texNo++) {
        if (self->textures[texNo] == nullptr || self->textures[texNo]->texInfo == nullptr) {
            break;
        }
    }

    if (texNo < id) {
        return false;
    }

    if (texNo == 4) {
        return false;
    }

    if (self->textures[3] != nullptr && self->textures[3]->texInfo == nullptr) {
        if (self->ownedFlags & NAVI_J2D_OWNS_TEXTURE(3)) {
            fn_80118BD0(self->textures[3], 1);
        }

        self->ownedFlags &= ~NAVI_J2D_OWNS_TEXTURE(3);
    }

    for (u8 i = 3; i > id; i--) {
        self->textures[i] = self->textures[i - 1];
        self->palettes[i] = self->palettes[i - 1];
        self->texNo[i] = self->texNo[i - 1];
    }

    self->textures[id] = tex;
    self->palettes[id] = nullptr;
    self->texNo[id] = NAVI_J2D_TEX_NO_NONE;
    ((NaviJ2DTevBlock*)self)->shiftDeleteFlag(id, true);
    self->ownedFlags &= ~NAVI_J2D_OWNS_TEXTURE(id);
    return true;
}

extern "C" bool fn_8016E1F4(J2DTevBlock4* self, u32 id, const void* timg) {
    if (id >= 4) return false;
    u8 slot = 0;
    if (timg && ((const u8*)timg)[8]) {
        u8* cursor = (u8*)self;
        u8* other;
        u8 used = 0;
        for (u32 i = 0; i < 4; cursor += 4, i++) {
            if (i == id) continue;
            other = *(u8**)(cursor + 0x8c);
            if (other && *(u8**)(other + 0x20) && (*(u8**)(other + 0x20))[8]) {
                int base = 0;
                int name = other[0x3a];
                if (name >= 16) base = 16;
                u8 index = name - base;
                if (index < 4) used |= 1 << index;
            }
        }
        for (u8 i = 0; i < 4; i++) {
            if (!(used & (1 << i))) {
                slot = i;
                break;
            }
        }
    }
    if (!self->mTextures[id]) {
        if (timg) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, slot);
                p[0x3b] &= 2;
            }
            self->mTextures[id] = (JUTTexture*)p;
            if (!self->mTextures[id]) return false;
            self->mUndeleteFlag |= 1 << id;
        } else {
            self->mUndeleteFlag &= ~(1 << id);
        }
    } else if (self->mUndeleteFlag & (1 << id)) {
        if (timg) {
            fn_80118C44(self->mTextures[id], timg, slot);
        } else {
            fn_80118BD0(self->mTextures[id], 1);
            self->mTextures[id] = nullptr;
            self->mUndeleteFlag &= ~(1 << id);
        }
    } else {
        self->mTextures[id] = nullptr;
        if (timg) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, 0);
                p[0x3b] &= 2;
            }
            self->mTextures[id] = (JUTTexture*)p;
            if (!self->mTextures[id]) return false;
            self->mUndeleteFlag |= 1 << id;
        }
    }
    fn_8015AB1C(self->mPalettes[id]);
    self->mPalettes[id] = nullptr;
    ((u16*)((u8*)self + 4))[id] = 0xFFFF;
    return true;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_8016E4E0(u8* p, u32 idx, void* val)
{
    int mask;
    if (idx >= 4) {
        return 0;
    }
    if (p[0xb0] & (mask = 1 << idx)) {
        fn_80118BD0(((void**)(p + 0x8c))[idx], 1);
    }
    ((void**)(p + 0x8c))[idx] = val;
    p[0xb0] &= ~mask;
    fn_8015AB1C(((void**)(p + 0x9c))[idx]);
    ((void**)(p + 0x9c))[idx] = 0;
    ((u16*)(p + 4))[idx] = 0xFFFF;
    return 1;
}

extern "C" bool fn_8016E590(u8* p, u32 index) {
    if (index >= 4) return false;
    if (p[0xb0] & (1 << index)) {
        fn_80118BD0(((void**)(p + 0x8c))[index], 1);
    }
    fn_8015AB1C(((void**)(p + 0x9c))[index]);
    for (u32 i = index; i < 3; i++) {
        ((void**)p)[i + 35] = ((void**)p)[i + 36];
        ((void**)p)[i + 39] = ((void**)p)[i + 40];
        ((u16*)p)[i + 2] = ((u16*)p)[i + 3];
    }
    *(void**)(p + 0x98) = NULL;
    *(void**)(p + 0xa8) = NULL;
    *(u16*)(p + 10) = 0xffff;
    ((VObj_8016CF64*)p)->vf41((u8)index, 0);
    return true;
}

extern "C" int fn_8016E7A0(u8* p, void* src)
{
    void* obj;
    DtorVObj_80166424* old;
    if (src == 0) {
        return 0;
    }
    obj = fn_8015A90C(0x70);
    if (obj != 0) {
        obj = fn_80119904(obj, src, 0);
    }
    if (obj == 0) {
        return 0;
    }
    if (p[0xb0] & 0x80) {
        old = *(DtorVObj_80166424**)(p + 0xac);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0xac) = obj;
    p[0xb0] = (p[0xb0] & 0x7f) | 0x80;
    return 1;
}

extern "C" int fn_8016E85C(u8* p, void* obj)
{
    DtorVObj_80166424* old;
    if (obj == 0) {
        return 0;
    }
    if (p[0xb0] & 0x80) {
        old = *(DtorVObj_80166424**)(p + 0xac);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0xac) = obj;
    p[0xb0] &= 0x7f;
    return 1;
}

extern "C" s32 fn_8016E8DC(u8* self, u32 idx, u32 c)
{
    u32 off;
    void** slot;

    if (idx >= 4) {
        return 0;
    }
    if (c != 0) {
        off = idx * 4;
        slot = (void**)(self + off + 0x9c);
        if (*slot == nullptr) {
            void* p = fn_8015A90C(0x18);
            if (p != nullptr) {
                fn_80119240(p, idx, c);
            }
            *slot = p;
            if (*slot == nullptr) {
                return 0;
            }
        } else {
            fn_80119240(*slot, 0, c);
        }
        if (*(void**)(self + off + 0x8c) != nullptr) {
            fn_80118F5C(*(void**)(self + off + 0x8c), *slot);
        }
    } else {
        slot = (void**)(self + idx * 4 + 0x9c);
        fn_8015AB1C(*slot);
        *slot = nullptr;
    }
    return 1;
}

extern "C" void fn_8016E9B4(u8* p, u8 n, u8 flag)
{
    u8 top = p[0xb0] & 0x80;
    p[0xb0] &= 0x7f;
    if (flag) {
        int mask = (1 << n) - 1;
        p[0xb0] = (p[0xb0] & mask) | ((p[0xb0] & ~mask) << 1);
    } else {
        p[0xb0] = (p[0xb0] & ((1 << n) - 1)) | ((int)(p[0xb0] & ~((1 << (n + 1)) - 1)) >> 1);
    }
    p[0xb0] |= top;
}

extern "C" void fn_8016EA3C(J2DTevBlock4* self)
{
    for (int i = 0; i < 4; i++) {
        self->loadTexture(GXTexMapID(i), i);
    }

    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevOrder(GXTevStageID(i), self->mOrders[i].getTexCoord(), self->mOrders[i].getTexMap(), self->mOrders[i].getColor());
    }

    for (int i = 0; i < 4; i++) {
        GXSetTevColorS10(i != 3 ? GXTevRegID(i + 1) : GX_TEVPREV, self->mColors[i]);
    }

    GXSetNumTevStages(self->mStageNum);
    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevColorIn(GXTevStageID(i), GXTevColorArg(self->mStages[i].getColorA()), GXTevColorArg(self->mStages[i].getColorB()),
                        GXTevColorArg(self->mStages[i].getColorC()), GXTevColorArg(self->mStages[i].getColorD()));
        GXSetTevAlphaIn(GXTevStageID(i), GXTevAlphaArg(self->mStages[i].getAlphaA()), GXTevAlphaArg(self->mStages[i].getAlphaB()),
                        GXTevAlphaArg(self->mStages[i].getAlphaC()), GXTevAlphaArg(self->mStages[i].getAlphaD()));
        GXSetTevColorOp(GXTevStageID(i), GXTevOp(self->mStages[i].getCOp()), GXTevBias(self->mStages[i].getCBias()),
                        GXTevScale(self->mStages[i].getCScale()), self->mStages[i].getCClamp(), GXTevRegID(self->mStages[i].getCReg()));
        GXSetTevAlphaOp(GXTevStageID(i), (GXTevOp)self->mStages[i].getAOp(), GXTevBias(self->mStages[i].getABias()),
                        GXTevScale(self->mStages[i].getAScale()), self->mStages[i].getAClamp(), GXTevRegID(self->mStages[i].getAReg()));
        GXSetTevKColorSel(GXTevStageID(i), self->mKColorSels[i] != 0xff ? GXTevKColorSel(self->mKColorSels[i]) : GX_TEV_KCSEL_1);
        GXSetTevKAlphaSel(GXTevStageID(i), self->mKAlphaSels[i] != 0xff ? GXTevKAlphaSel(self->mKAlphaSels[i]) : GX_TEV_KASEL_1);
    }
    for (int i = 0; i < 4; i++) {
        GXSetTevKColor(GXTevKColorID(i), self->mKColors[i]);
    }
    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevSwapMode(GXTevStageID(i), GXTevSwapSel(self->mStages[i].getRasSel()), GXTevSwapSel(self->mStages[i].getTexSel()));
    }
    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable(GXTevSwapSel(i), GXTevColorChan(self->mSwapModeTables[i].getR()), GXTevColorChan(self->mSwapModeTables[i].getG()),
                              GXTevColorChan(self->mSwapModeTables[i].getB()), GXTevColorChan(self->mSwapModeTables[i].getA()));
    }
    for (u8 i = 0; i < self->mStageNum; i++) {
        fn_80169898(&self->mIndStages[i], i);
    }
}

extern "C" void fn_8016ED24(u8* p, int unused, u32 idx)
{
    u8* obj;
    if (idx >= 4) {
        return;
    }
    obj = ((u8**)(p + 0x8c))[idx];
    if (obj != 0 && *(void**)(obj + 0x20) != 0) {
        fn_801191F0(obj);
    }
}

extern "C" void *lbl_802987D0[];
extern "C" void* fn_8016ED6C(u8* self) {
    struct Obj {
        virtual void initialize();
    };
    *(void**)self = lbl_80298B14;
    *(void**)self = lbl_802987D0;
    fn_801E0DB8(self + 0x16, (void*)fn_80172444, 0, 4, 8);
    fn_801E0DB8(self + 0x36, (void*)fn_80172464, 0, 8, 4);
    fn_801E0DB8(self + 0x57, (void*)fn_801721FC, 0, 8, 8);
    fn_801E0DB8(self + 0x98, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 4);
    fn_801E0DB8(self + 0xb8, (void*)fn_801721F0, 0, 1, 4);
    fn_801E0DB8(self + 0xbc, (void*)fn_8017215C, 0, 4, 8);
    *(u32*)(self + 0xdc) = 0;
    *(u32*)(self + 0xe0) = 0;
    *(u32*)(self + 0xe4) = 0;
    *(u32*)(self + 0xe8) = 0;
    *(u32*)(self + 0xec) = 0;
    *(u32*)(self + 0xf0) = 0;
    *(u32*)(self + 0xf4) = 0;
    *(u32*)(self + 0xf8) = 0;
    *(u8*)(self + 0x120) = 0;
    ((Obj*)self)->initialize();
    return self;
}

extern "C" void* lbl_802987D0[];
extern "C" void* fn_8016EE94(u8* self, s16 param_2) {
    if (self != nullptr) {
        s32 i;
        *(void**)self = lbl_802987D0;
        for (i = 0; i < 8; i++) {
            if (self[0x120] & (1 << i)) {
                fn_80118BD0(*(void**)(self + 0xdc + i * 4), 1);
            }
            fn_8015AB1C(*(void**)(self + 0xfc + i * 4));
        }
        if (self[0x121] != 0) {
            void* p = *(void**)(self + 0x11c);
            if (p != nullptr) {
                ((VObj_8016C34C*)p)->v0(1);
            }
        }
        if (self != nullptr) {
            *(void**)self = lbl_80298B14;
        }
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" s32 fn_8016F424(u8* self, u8 count)
{
    u8 i;
    for (i = 0; i < count; i++) {
        if (i >= 8) {
            return 0;
        }
        if (((void**)(self + 0xdc))[i] == nullptr) {
            u8* p = (u8*)fn_8015A90C(0x40);
            if (p != nullptr) {
                p[0x3b] = p[0x3b] & 2;
                *(u32*)(p + 0x28) = 0;
                *(u32*)(p + 0x20) = 0;
            }
            ((void**)(self + 0xdc))[i] = p;
            if (((void**)(self + 0xdc))[i] == nullptr) {
                return 0;
            }
        }
        self[0x120] = self[0x120] | (1 << i);
    }
    return 1;
}

extern "C" bool fn_8016F8D4(NaviJ2DTevBlock8* self, u32 id, NaviJUTTexture* tex)
{
    if (id >= 8 || tex == nullptr) {
        return false;
    }

    u8 texNo = 0;
    for (; texNo < 8; texNo++) {
        if (self->textures[texNo] == nullptr || self->textures[texNo]->texInfo == nullptr) {
            break;
        }
    }

    if (texNo < id) {
        return false;
    }

    if (texNo == 8) {
        return false;
    }

    if (self->textures[7] != nullptr && self->textures[7]->texInfo == nullptr) {
        if (self->ownedFlags & NAVI_J2D_OWNS_TEXTURE(7)) {
            fn_80118BD0(self->textures[7], 1);
        }

        self->ownedFlags &= ~NAVI_J2D_OWNS_TEXTURE(7);
    }

    for (u8 i = 7; i > id; i--) {
        self->textures[i] = self->textures[i - 1];
        self->palettes[i] = self->palettes[i - 1];
        self->texNo[i] = self->texNo[i - 1];
    }

    self->textures[id] = tex;
    self->palettes[id] = nullptr;
    self->texNo[id] = NAVI_J2D_TEX_NO_NONE;
    ((NaviJ2DTevBlock*)self)->shiftDeleteFlag(id, true);
    self->ownedFlags &= ~NAVI_J2D_OWNS_TEXTURE(id);
    return true;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" bool fn_8016FA6C(J2DTevBlock8* self, u32 id, const ResTIMG* timg) {
    if (id >= 8) {
        return false;
    }

    u8 slot = 0;
    if (timg != nullptr && timg->mPaletteFormat != 0) {
        u8 used = 0;
        for (int i = 0; i < 8; i++) {
            if (i == id) {
                continue;
            }
            if (!self->mTextures[i]) {
                continue;
            }
            const ResTIMG* texInfo = self->mTextures[i]->getTexInfo();
            if (!texInfo) {
                continue;
            }
            if (!texInfo->mPaletteFormat) {
                continue;
            }
            GXTlut tlutName = self->mTextures[i]->getTlutName();
            u8 bVar1 = tlutName - (tlutName >= GX_BIGTLUT0 ? GX_BIGTLUT0 : GX_TLUT0);
            if (bVar1 < 8) {
                used |= 1 << bVar1;
            }
        }
        for (u8 i = 0; i < 4; i++) {
            if (!(used & (1 << i))) {
                slot = i;
                break;
            }
        }
    }

    if (self->mTextures[id] == nullptr) {
        if (timg != nullptr) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, slot);
                p[0x3b] &= 2;
            }
            self->mTextures[id] = (JUTTexture*)p;
            if (self->mTextures[id] == nullptr) {
                return false;
            }
            self->mUndeleteFlag |= 1 << id;
        } else {
            self->mUndeleteFlag &= ~(1 << id);
        }
    } else if (self->mUndeleteFlag & (1 << id)) {
        if (timg != nullptr) {
            fn_80118C44(self->mTextures[id], timg, slot);
        } else {
            fn_80118BD0(self->mTextures[id], 1);
            self->mTextures[id] = nullptr;
            self->mUndeleteFlag &= ~(1 << id);
        }
    } else {
        self->mTextures[id] = nullptr;
        if (timg != nullptr) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, 0);
                p[0x3b] &= 2;
            }
            self->mTextures[id] = (JUTTexture*)p;
            if (self->mTextures[id] == nullptr) {
                return false;
            }
            self->mUndeleteFlag |= 1 << id;
        }
    }

    fn_8015AB1C(self->mPalettes[id]);
    self->mPalettes[id] = nullptr;
    self->mTexIndices[id] = 0xFFFF;
    return true;
}
#pragma pop

#pragma use_lmw_stmw off
extern "C" int fn_8016FD58(u8* p, u32 idx, void* val)
{
    int mask;
    if (idx >= 8) {
        return 0;
    }
    if (p[0x120] & (mask = 1 << idx)) {
        fn_80118BD0(((void**)(p + 0xdc))[idx], 1);
    }
    ((void**)(p + 0xdc))[idx] = val;
    p[0x120] &= ~mask;
    fn_8015AB1C(((void**)(p + 0xfc))[idx]);
    ((void**)(p + 0xfc))[idx] = 0;
    ((u16*)(p + 4))[idx] = 0xFFFF;
    return 1;
}

extern "C" bool fn_8016FE08(NaviJ2DTevBlock8* p, u32 index) {
    if (index >= 8) return false;
    if (p->ownedFlags & (1 << index))
        fn_80118BD0(p->textures[index], 1);
    fn_8015AB1C(p->palettes[index]);
    for (u32 i = index; i < 7; i++) {
        p->textures[i] = p->textures[i + 1];
        p->palettes[i] = p->palettes[i + 1];
        p->texNo[i] = p->texNo[i + 1];
    }
    p->textures[7] = 0;
    p->palettes[7] = 0;
    p->texNo[7] = 0xffff;
    ((NaviJ2DTevBlock*)p)->shiftDeleteFlag(index, false);
    return true;
}

#pragma use_lmw_stmw reset

extern "C" int fn_80170018(u8* p, void* src)
{
    void* obj;
    DtorVObj_80166424* old;
    if (src == 0) {
        return 0;
    }
    obj = fn_8015A90C(0x70);
    if (obj != 0) {
        obj = fn_80119904(obj, src, 0);
    }
    if (obj == 0) {
        return 0;
    }
    if (p[0x121]) {
        old = *(DtorVObj_80166424**)(p + 0x11c);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0x11c) = obj;
    p[0x121] = 1;
    return 1;
}

extern "C" int fn_801700CC(u8* p, void* obj)
{
    DtorVObj_80166424* old;
    if (obj == 0) {
        return 0;
    }
    if (p[0x121]) {
        old = *(DtorVObj_80166424**)(p + 0x11c);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0x11c) = obj;
    p[0x121] = 0;
    return 1;
}

extern "C" s32 fn_80170148(u8* self, u32 idx, u32 c)
{
    if (idx >= 8) {
        return 0;
    }
    if (c != 0) {
        if (((void**)(self + 0xfc))[idx] == nullptr) {
            void* p = fn_8015A90C(0x18);
            if (p != nullptr) {
                fn_80119240(p, idx, c);
            }
            ((void**)(self + 0xfc))[idx] = p;
            if (((void**)(self + 0xfc))[idx] == nullptr) {
                return 0;
            }
        } else {
            fn_80119240(((void**)(self + 0xfc))[idx], 0, c);
        }
        if (((void**)(self + 0xdc))[idx] != nullptr) {
            fn_80118F5C(((void**)(self + 0xdc))[idx], ((void**)(self + 0xfc))[idx]);
        }
    } else {
        fn_8015AB1C(((void**)(self + 0xfc))[idx]);
        ((void**)(self + 0xfc))[idx] = nullptr;
    }
    return 1;
}

extern "C" void fn_80170220(u8* p, u32 bit, u8 flag) {
    if (flag != 0) {
        u32 mask = (1 << (u8)bit) - 1;
        u8 v = p[0x120];
        p[0x120] = (v & mask) | ((v & ~mask) << 1);
        return;
    }
    {
        u32 mask = (1 << ((u8)bit + 1)) - 1;
        u8 v = p[0x120];
        p[0x120] = (v & ((1 << (u8)bit) - 1)) | ((s32)(v & ~mask) >> 1);
    }
}

extern "C" void fn_8017028C(J2DTevBlock8* self)
{
    for (int i = 0; i < 8; i++) {
        self->loadTexture(GXTexMapID(i), i);
    }

    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevOrder(GXTevStageID(i), self->mOrders[i].getTexCoord(), self->mOrders[i].getTexMap(), self->mOrders[i].getColor());
    }

    for (int i = 0; i < 4; i++) {
        GXSetTevColorS10(i != 3 ? GXTevRegID(i + 1) : GX_TEVPREV, self->mColors[i]);
    }

    GXSetNumTevStages(self->mStageNum);
    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevColorIn(GXTevStageID(i), GXTevColorArg(self->mStages[i].getColorA()), GXTevColorArg(self->mStages[i].getColorB()),
                        GXTevColorArg(self->mStages[i].getColorC()), GXTevColorArg(self->mStages[i].getColorD()));
        GXSetTevAlphaIn(GXTevStageID(i), GXTevAlphaArg(self->mStages[i].getAlphaA()), GXTevAlphaArg(self->mStages[i].getAlphaB()),
                        GXTevAlphaArg(self->mStages[i].getAlphaC()), GXTevAlphaArg(self->mStages[i].getAlphaD()));
        GXSetTevColorOp(GXTevStageID(i), GXTevOp(self->mStages[i].getCOp()), GXTevBias(self->mStages[i].getCBias()),
                        GXTevScale(self->mStages[i].getCScale()), self->mStages[i].getCClamp(), GXTevRegID(self->mStages[i].getCReg()));
        GXSetTevAlphaOp(GXTevStageID(i), (GXTevOp)self->mStages[i].getAOp(), GXTevBias(self->mStages[i].getABias()),
                        GXTevScale(self->mStages[i].getAScale()), self->mStages[i].getAClamp(), GXTevRegID(self->mStages[i].getAReg()));
        GXSetTevKColorSel(GXTevStageID(i), self->mKColorSels[i] != 0xff ? GXTevKColorSel(self->mKColorSels[i]) : GX_TEV_KCSEL_1);
        GXSetTevKAlphaSel(GXTevStageID(i), self->mKAlphaSels[i] != 0xff ? GXTevKAlphaSel(self->mKAlphaSels[i]) : GX_TEV_KASEL_1);
    }
    for (int i = 0; i < 4; i++) {
        GXSetTevKColor(GXTevKColorID(i), self->mKColors[i]);
    }
    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevSwapMode(GXTevStageID(i), GXTevSwapSel(self->mStages[i].getRasSel()), GXTevSwapSel(self->mStages[i].getTexSel()));
    }
    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable(GXTevSwapSel(i), GXTevColorChan(self->mSwapModeTables[i].getR()), GXTevColorChan(self->mSwapModeTables[i].getG()),
                              GXTevColorChan(self->mSwapModeTables[i].getB()), GXTevColorChan(self->mSwapModeTables[i].getA()));
    }
    for (u8 i = 0; i < self->mStageNum; i++) {
        fn_80169898(&self->mIndStages[i], i);
    }
}

extern "C" void fn_80170574(u8* p, int unused, u32 idx) {
    u8* obj;
    if (idx >= 8) {
        return;
    }
    obj = ((u8**)(p + 0xdc))[idx];
    if (obj != 0 && *(void**)(obj + 0x20) != 0) {
        fn_801191F0(obj);
    }
}

extern "C" void* lbl_802986F8[ ];
extern "C" void* fn_801705BC(u8* self) {
    *(void**)self = lbl_80298B14;
    *(void**)self = lbl_802986F8;
    fn_801E0DB8(self + 0x16, (void*)fn_80172444, 0, 4, 16);
    fn_801E0DB8(self + 0x56, (void*)fn_80172464, 0, 8, 4);
    fn_801E0DB8(self + 0x77, (void*)fn_801721FC, 0, 8, 16);
    fn_801E0DB8(self + 0xf8, (void*)__ct__Q28JUtility6TColorFv, 0, 4, 4);
    fn_801E0DB8(self + 0x128, (void*)fn_801721F0, 0, 1, 4);
    fn_801E0DB8(self + 0x12c, (void*)fn_8017215C, 0, 4, 16);
    *(u32*)(self + 0x16c) = 0;
    *(u32*)(self + 0x170) = 0;
    *(u32*)(self + 0x174) = 0;
    *(u32*)(self + 0x178) = 0;
    *(u32*)(self + 0x17c) = 0;
    *(u32*)(self + 0x180) = 0;
    *(u32*)(self + 0x184) = 0;
    *(u32*)(self + 0x188) = 0;
    *(u8*)(self + 0x1b0) = 0;
    ((NaviJ2DTevBlock*)self)->initialize();
    return self;
}

extern "C" void* lbl_802986F8[];
extern "C" void* fn_801706E4(u8* self, s16 param_2)
{
	if (self != nullptr) {
		s32 i;
		*(void**)self = lbl_802986F8;
		for (i = 0; i < 8; i++) {
			if (self[0x1b0] & (1 << i)) {
				fn_80118BD0(*(void**)(self + 0x16c + i * 4), 1);
			}
			fn_8015AB1C(*(void**)(self + 0x18c + i * 4));
		}
		if (self[0x1b1] != 0) {
			void* p = *(void**)(self + 0x1ac);
			if (p != nullptr) {
				((VObj_8016C34C*)p)->v0(1);
			}
		}
		if (self != nullptr) {
			*(void**)self = lbl_80298B14;
		}
		if (param_2 > 0) {
			fn_8015AB1C(self);
		}
	}
	return self;
}

extern "C" s32 fn_80170D0C(u8* self, u8 count) {
    u8 i;

    for (i = 0; i < count; i++) {
        u32 off;
        u8* obj;

        if (i >= 8) {
            return 0;
        }
        off = (i * 4) + 0x16c;
        if (*(void**)((u32)self + off) == nullptr) {
            obj = (u8*)fn_8015A90C(0x40);
            if (obj != nullptr) {
                obj[0x3b] = obj[0x3b] & 2;
                *(u32*)(obj + 0x28) = 0;
                *(u32*)(obj + 0x20) = 0;
            }
            *(void**)((u32)self + off) = obj;
            if (*(void**)((u32)self + off) == nullptr) {
                return 0;
            }
            self[0x1b0] = self[0x1b0] | (1 << (u8)i);
        }
    }
    return 1;
}

extern "C" bool fn_801711BC(NaviJ2DTevBlock16* self, u32 id, NaviJUTTexture* tex)
{
    if (id >= 8 || tex == nullptr) {
        return false;
    }

    u8 texNo = 0;
    for (; texNo < 8; texNo++) {
        if (self->textures[texNo] == nullptr || self->textures[texNo]->texInfo == nullptr) {
            break;
        }
    }

    if (texNo < id) {
        return false;
    }

    if (texNo == 8) {
        return false;
    }

    if (self->textures[7] != nullptr && self->textures[7]->texInfo == nullptr) {
        if (self->ownedFlags & NAVI_J2D_OWNS_TEXTURE(7)) {
            fn_80118BD0(self->textures[7], 1);
        }

        self->ownedFlags &= 0x7F;
    }

    for (u8 i = 7; i > id; i--) {
        self->textures[i] = self->textures[i - 1];
        self->palettes[i] = self->palettes[i - 1];
        self->texNo[i] = self->texNo[i - 1];
    }

    self->textures[id] = tex;
    self->palettes[id] = nullptr;
    self->texNo[id] = NAVI_J2D_TEX_NO_NONE;
    ((NaviJ2DTevBlock*)self)->shiftDeleteFlag(id, true);
    self->ownedFlags &= ~NAVI_J2D_OWNS_TEXTURE(id);
    return true;
}

extern "C" bool fn_80171354(J2DTevBlock16* self, u32 id, const void* timg) {
    if (id >= 8) return false;
    u8 slot = 0;
    if (timg && ((const u8*)timg)[8]) {
        u8* cursor = (u8*)self;
        u8* other;
        u8 used = 0;
        for (u32 i = 0; i < 8; cursor += 4, i++) {
            if (i == id) continue;
            other = *(u8**)(cursor + 0x16c);
            if (other && *(u8**)(other + 0x20) && (*(u8**)(other + 0x20))[8]) {
                int base = 0;
                int name = other[0x3a];
                if (name >= 16) base = 16;
                u8 index = name - base;
                if (index < 8) used |= 1 << index;
            }
        }
        for (u8 i = 0; i < 4; i++) {
            if (!(used & (1 << i))) {
                slot = i;
                break;
            }
        }
    }
    if (!self->mTextures[id]) {
        if (timg) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, slot);
                p[0x3b] &= 2;
            }
            self->mTextures[id] = (JUTTexture*)p;
            if (!self->mTextures[id]) return false;
            self->mUndeleteFlag |= 1 << id;
        } else {
            self->mUndeleteFlag &= ~(1 << id);
        }
    } else if (self->mUndeleteFlag & (1 << id)) {
        if (timg) {
            fn_80118C44(self->mTextures[id], timg, slot);
        } else {
            fn_80118BD0(self->mTextures[id], 1);
            self->mTextures[id] = nullptr;
            self->mUndeleteFlag &= ~(1 << id);
        }
    } else {
        self->mTextures[id] = nullptr;
        if (timg) {
            u8* p = (u8*)__nw__FUl(0x40);
            if (p != nullptr) {
                *(void**)(p + 0x28) = nullptr;
                fn_80118C44(p, timg, 0);
                p[0x3b] &= 2;
            }
            self->mTextures[id] = (JUTTexture*)p;
            if (!self->mTextures[id]) return false;
            self->mUndeleteFlag |= 1 << id;
        }
    }
    fn_8015AB1C(self->mPalettes[id]);
    self->mPalettes[id] = nullptr;
    ((u16*)((u8*)self + 4))[id] = 0xFFFF;
    return true;
}

extern "C" int fn_80171640(u8* p, u32 idx, void* val)
{
    int mask;
    if (idx >= 8) {
        return 0;
    }
    if (p[0x1b0] & (mask = 1 << idx)) {
        fn_80118BD0(((void**)(p + 0x16c))[idx], 1);
    }
    ((void**)(p + 0x16c))[idx] = val;
    p[0x1b0] &= ~mask;
    fn_8015AB1C(((void**)(p + 0x18c))[idx]);
    ((void**)(p + 0x18c))[idx] = 0;
    ((u16*)(p + 4))[idx] = 0xFFFF;
    return 1;
}

extern "C" bool fn_801716F0(NaviJ2DTevBlock16* self, u32 id)
{
    if (id >= 8) {
        return false;
    }

    if (self->ownedFlags & (1 << id)) {
        fn_80118BD0(self->textures[id], 1);
    }
    fn_8015AB1C(self->palettes[id]);

    for (u32 i = id; i < 7; i++) {
        self->textures[i] = self->textures[i + 1];
        self->palettes[i] = self->palettes[i + 1];
        self->texNo[i]    = self->texNo[i + 1];
    }

    self->textures[7] = nullptr;
    self->palettes[7] = nullptr;
    self->texNo[7]    = 0xFFFF;
    ((NaviJ2DTevBlock*)self)->shiftDeleteFlag(id, false);
    return true;
}

extern "C" int fn_80171900(u8* p, void* src)
{
    void* obj;
    DtorVObj_80166424* old;
    if (src == 0) {
        return 0;
    }
    obj = fn_8015A90C(0x70);
    if (obj != 0) {
        obj = fn_80119904(obj, src, 0);
    }
    if (obj == 0) {
        return 0;
    }
    if (p[0x1b1]) {
        old = *(DtorVObj_80166424**)(p + 0x1ac);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0x1ac) = obj;
    p[0x1b1] = 1;
    return 1;
}

#pragma pop
extern "C" int fn_801719B4(u8* p, DtorVObj_80166424* obj) {
    DtorVObj_80166424* old;
    if (obj == 0) {
        return 0;
    }
    if (p[0x1b1]) {
        old = *(DtorVObj_80166424**)(p + 0x1ac);
        if (old != 0) {
            old->Destroy(1);
        }
    }
    *(void**)(p + 0x1ac) = obj;
    p[0x1b1] = 0;
    return 1;
}

extern "C" s32 fn_80171A30(u8* self, u32 a, u32 c)
{
    void* q;
    u8* p;
    u32 idx;

    if (a >= 8) {
        return 0;
    }
    if (c != 0) {
        idx = a * 4;
        p = self + idx;
        if (*(void**)(p + 0x18c) == nullptr) {
            q = fn_8015A90C(0x18);
            if (q != nullptr) {
                fn_80119240(q, a, c);
            }
            *(void**)(p + 0x18c) = q;
            if (*(void**)(p + 0x18c) == nullptr) {
                return 0;
            }
        } else {
            fn_80119240(*(void**)(p + 0x18c), 0, c);
        }
        if (*(void**)(self + idx + 0x16c) != nullptr) {
            fn_80118F5C(*(void**)(self + idx + 0x16c), *(void**)(p + 0x18c));
        }
    } else {
        fn_8015AB1C(*(void**)(self + a * 4 + 0x18c));
        *(void**)(self + a * 4 + 0x18c) = nullptr;
    }
    return 1;
}

extern "C" void fn_801191F0(void* p);
extern "C" void fn_80171B08(u8* p, u32 bit, u8 flag) {
    if (flag != 0) {
        u32 mask = (1 << (u8)bit) - 1;
        u8 v = p[0x1b0];
        p[0x1b0] = (v & mask) | ((v & ~mask) << 1);
        return;
    }
    {
        u32 mask = (1 << ((u8)bit + 1)) - 1;
        u8 v = p[0x1b0];
        p[0x1b0] = (v & ((1 << (u8)bit) - 1)) | ((s32)(v & ~mask) >> 1);
    }
}

extern "C" void fn_80171B74(J2DTevBlock16* self)
{
    for (int i = 0; i < 8; i++) {
        self->loadTexture(GXTexMapID(i), i);
    }

    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevOrder(GXTevStageID(i), self->mOrders[i].getTexCoord(), self->mOrders[i].getTexMap(), self->mOrders[i].getColor());
    }

    for (int i = 0; i < 4; i++) {
        GXSetTevColorS10(i != 3 ? GXTevRegID(i + 1) : GX_TEVPREV, self->mColors[i]);
    }

    GXSetNumTevStages(self->mStageNum);
    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevColorIn(GXTevStageID(i), GXTevColorArg(self->mStages[i].getColorA()), GXTevColorArg(self->mStages[i].getColorB()),
                        GXTevColorArg(self->mStages[i].getColorC()), GXTevColorArg(self->mStages[i].getColorD()));
        GXSetTevAlphaIn(GXTevStageID(i), GXTevAlphaArg(self->mStages[i].getAlphaA()), GXTevAlphaArg(self->mStages[i].getAlphaB()),
                        GXTevAlphaArg(self->mStages[i].getAlphaC()), GXTevAlphaArg(self->mStages[i].getAlphaD()));
        GXSetTevColorOp(GXTevStageID(i), GXTevOp(self->mStages[i].getCOp()), GXTevBias(self->mStages[i].getCBias()),
                        GXTevScale(self->mStages[i].getCScale()), self->mStages[i].getCClamp(), GXTevRegID(self->mStages[i].getCReg()));
        GXSetTevAlphaOp(GXTevStageID(i), (GXTevOp)self->mStages[i].getAOp(), GXTevBias(self->mStages[i].getABias()),
                        GXTevScale(self->mStages[i].getAScale()), self->mStages[i].getAClamp(), GXTevRegID(self->mStages[i].getAReg()));
        GXSetTevKColorSel(GXTevStageID(i), self->mKColorSels[i] != 0xff ? GXTevKColorSel(self->mKColorSels[i]) : GX_TEV_KCSEL_1);
        GXSetTevKAlphaSel(GXTevStageID(i), self->mKAlphaSels[i] != 0xff ? GXTevKAlphaSel(self->mKAlphaSels[i]) : GX_TEV_KASEL_1);
    }
    for (int i = 0; i < 4; i++) {
        GXSetTevKColor(GXTevKColorID(i), self->mKColors[i]);
    }
    for (int i = 0; i < self->mStageNum; i++) {
        GXSetTevSwapMode(GXTevStageID(i), GXTevSwapSel(self->mStages[i].getRasSel()), GXTevSwapSel(self->mStages[i].getTexSel()));
    }
    for (int i = 0; i < 4; i++) {
        GXSetTevSwapModeTable(GXTevSwapSel(i), GXTevColorChan(self->mSwapModeTables[i].getR()), GXTevColorChan(self->mSwapModeTables[i].getG()),
                              GXTevColorChan(self->mSwapModeTables[i].getB()), GXTevColorChan(self->mSwapModeTables[i].getA()));
    }
    for (u8 i = 0; i < self->mStageNum; i++) {
        fn_80169898(&self->mIndStages[i], i);
    }
}

extern "C" void fn_80171E5C(u8* p, u32 unused, u32 idx) {
    u8* obj;
    if (idx >= 8) {
        return;
    }
    obj = ((u8**)(p + 0x16c))[idx];
    if (obj != 0 && *(void**)(obj + 0x20) != 0) {
        fn_801191F0(obj);
    }
}

extern "C" void fn_80171EA4(u8* p) {
    extern u8 lbl_80301AB4[2];
    extern u8 lbl_80301AC0[2];
    p[4] = 0;
    for (int i = 0; i < 4; i++) {
        p[5+i*2] = lbl_80301AB4[0];
        p[6+i*2] = lbl_80301AB4[1];
    }
    Rec_80174620* m = (Rec_80174620*)(p + 16);
    for (int i = 3; i > 0; --i, ++m) {
        m[0].a.x = lbl_8020225C.a.x;
        m[0].a.y = lbl_8020225C.a.y;
        m[0].a.z = lbl_8020225C.a.z;
        m[0].b.x = lbl_8020225C.b.x;
        m[0].b.y = lbl_8020225C.b.y;
        m[0].b.z = lbl_8020225C.b.z;
        m[0].g = lbl_8020225C.g;
    }
    for (int i = 0; i < 4; i++) {
        p[100+i*2] = lbl_80301AC0[0];
        p[101+i*2] = lbl_80301AC0[1];
    }
}

extern "C" void fn_801DE24C(s32);
extern "C" void fn_801698EC(u8* p, s32 x);
extern "C" void fn_8016991C(u8* p, s32 x);
extern "C" void fn_8016994C(u8* p, s32 x);
#pragma dont_inline on
extern "C" void fn_80171FEC(void* param_1)
{
    u8* self = (u8*)param_1;
    u32 i;
    fn_801DE24C(self[4]);
    for (i = 0; (u8)i < self[4]; i++) {
        fn_801698EC(self + 0x10 + (u8)i * 0x1c, i);
    }
    for (i = 0; (u8)i < self[4]; i++) {
        fn_8016991C(self + 0x64 + (u8)i * 2, i);
    }
    for (i = 0; (u8)i < self[4]; i++) {
        fn_8016994C(self + 0x5 + (u8)i * 2, i);
    }
}
#pragma dont_inline reset
extern "C" u8 lbl_80301ADC;
extern "C" void fn_801721F0(u8* p) {
    *p = lbl_80301ADC;
}

extern "C" void* fn_801721FC(void* self) {
    void fn_80172264(void* p, char* q);
    fn_80172264(self, lbl_80202278);
    u8* p = (u8*)self;
    p[7] = (p[7] & ~0x0c) | (((u8)lbl_80301AC8[1]) << 2);
    p[7] = (p[7] & ~3) | lbl_80301AC8[0];
    return self;
}

extern "C" void fn_80172264(void* p, char* q) {
    J2DTevStage* stage = (J2DTevStage*)p;
    const J2DTevStageInfo& info = *(const J2DTevStageInfo*)q;
    stage->setTevColorAB(info.mColorA, info.mColorB);
    int colorOp = info.mCOp;
    stage->setTevColorCD(info.mColorC, info.mColorD);
    stage->setTevColorOp(colorOp, info.mCBias, info.mCScale, info.mCClamp, info.mCReg);
    int c = info.mAlphaC;
    int op = info.mAOp;
    int d = info.mAlphaD;
    int a = info.mAlphaA;
    int b = info.mAlphaB;
    int reg = info.mAReg;
    int clamp = info.mAClamp;
    int scale = info.mAScale;
    int bias = info.mABias;
    stage->setAlphaABCD(a, b, c, d);
    stage->setTevAlphaOp(op, bias, scale, clamp, reg);
}

extern "C" void fn_80172464(void)
{
}

extern "C" u32 fn_80172468(void)
{
    return 0x49424c46;
}

extern "C" void fn_80172474(int param_1, u8 param_2)
{
    *(u8*)(param_1 + 4) = param_2;
}

extern "C" u8 fn_8017247C(int param_1)
{
    return *(u8*)(param_1 + 4);
}

static inline void setTevSwapMode(J2DTevStage& stage, const J2DTevSwapModeInfo& info)
{
    // NT masks the texture selector to a byte before shifting it.
    stage.setTexSel((u8)info.mTexSel);
    stage.setRasSel(info.mRasSel);
}

// NT's J2DTevBlock virtual methods still have provisional names in this unit.
extern "C" {
u32 fn_801725D8() { return JBT_Tev16; }
u32 fn_801725E4() { return 16; }
void fn_801725EC(J2DTevBlock16* p, u32 i, u16 texNo) { p->mTexIndices[i] = texNo; }
u16 fn_801725FC(const J2DTevBlock16* p, u32 i) { return p->mTexIndices[i]; }
void fn_8017260C(J2DTevBlock16* p, u16 fontNo) { p->mFontNo = fontNo; }
u16 fn_80172614(const J2DTevBlock16* p) { return p->mFontNo; }
// J2DTevBlock16::setTevOrder: sets which texture coordinate, texture map and color channel a TEV stage uses.
void J2DTevBlock16_setTevOrder(J2DTevBlock16* block, u32 stage, J2DTevOrder order) { block->mOrders[stage] = order; }
J2DTevOrder* fn_80172640(J2DTevBlock16* p, u32 i) { return p->mOrders + i; }
void fn_80172654(J2DTevBlock16* p, u32 i, J2DGXColorS10 color) { p->mColors[i] = color; }
J2DGXColorS10* fn_80172680(J2DTevBlock16* p, u32 i) { return p->mColors + i; }
void fn_80172694(J2DTevBlock16* p, u32 i, JUtility::TColor color) { p->mKColors[i] = color; }
JUtility::TColor* fn_801726C0(J2DTevBlock16* p, u32 i) { return p->mKColors + i; }
void fn_801726D4(J2DTevBlock16* p, u32 i, u8 sel) { p->mKColorSels[i] = sel; }
u8 fn_801726E0(J2DTevBlock16* p, u32 i) { return p->mKColorSels[i]; }
void fn_801726EC(J2DTevBlock16* p, u32 i, u8 sel) { p->mKAlphaSels[i] = sel; }
u8 fn_801726F8(J2DTevBlock16* p, u32 i) { return p->mKAlphaSels[i]; }
void fn_80172704(J2DTevBlock16* p, u8 count) { p->J2DTevBlock16::setTevStageNum(count); }
u8 fn_8017270C(const J2DTevBlock16* p) { return p->J2DTevBlock16::getTevStageNum(); }
void fn_80172714(J2DTevBlock16* p, u32 i, J2DTevStage stage) { p->mStages[i] = stage; }
J2DTevStage* fn_80172750(J2DTevBlock16* p, u32 i) { return p->mStages + i; }
void fn_80172764(J2DTevBlock16* p, u32 i, J2DTevSwapModeInfo info) { setTevSwapMode(p->mStages[i], info); }
void fn_8017279C(J2DTevBlock16* p, u32 i, J2DTevSwapModeTable table) { p->mSwapModeTables[i] = table; }
J2DTevSwapModeTable* fn_801727AC(J2DTevBlock16* p, u32 i) { return p->mSwapModeTables + i; }
void fn_801727BC(J2DTevBlock16* p, u32 i, J2DIndTevStage stage) { p->mIndStages[i] = stage; }
J2DIndTevStage* fn_801727D0(J2DTevBlock16* p, u32 i) { return p->mIndStages + i; }
bool fn_801727E4(J2DTevBlock16* p, u32 i, const ResTIMG* image) { return p->insertTexture(i, image, nullptr); }
JUTTexture* fn_80172814(J2DTevBlock16* p, u32 i) { return p->J2DTevBlock16::getTexture(i); }
JUTPalette* fn_80172834(J2DTevBlock16* p, u32 i) { return p->J2DTevBlock16::getPalette(i); }
JUTFont* fn_80172854(J2DTevBlock16* p) { return p->mFont; }
void fn_8017285C(J2DTevBlock16* p, u8 mask) { p->mUndeleteFlag &= mask; }
void fn_8017286C(J2DTevBlock16* p) { p->J2DTevBlock16::setFontUndeleteFlag(); }

u32 fn_80172878() { return JBT_Tev8; }
u32 fn_80172884() { return 8; }
void fn_8017288C(J2DTevBlock8* p, u32 i, u16 texNo) { p->mTexIndices[i] = texNo; }
u16 fn_8017289C(const J2DTevBlock8* p, u32 i) { return p->mTexIndices[i]; }
void fn_801728AC(J2DTevBlock8* p, u16 fontNo) { p->mFontNo = fontNo; }
u16 fn_801728B4(const J2DTevBlock8* p) { return p->mFontNo; }
void fn_801728BC(J2DTevBlock8* p, u32 i, J2DTevOrder order) { p->mOrders[i] = order; }
J2DTevOrder* fn_801728E0(J2DTevBlock8* p, u32 i) { return p->mOrders + i; }
void fn_801728F4(J2DTevBlock8* p, u32 i, J2DGXColorS10 color) { p->mColors[i] = color; }
J2DGXColorS10* fn_80172920(J2DTevBlock8* p, u32 i) { return p->mColors + i; }
void fn_80172934(J2DTevBlock8* p, u32 i, JUtility::TColor color) { p->mKColors[i] = color; }
JUtility::TColor* fn_80172960(J2DTevBlock8* p, u32 i) { return p->mKColors + i; }
void fn_80172974(J2DTevBlock8* p, u32 i, u8 sel) { p->mKColorSels[i] = sel; }
u8 fn_80172980(J2DTevBlock8* p, u32 i) { return p->mKColorSels[i]; }
void fn_8017298C(J2DTevBlock8* p, u32 i, u8 sel) { p->mKAlphaSels[i] = sel; }
u8 fn_80172998(J2DTevBlock8* p, u32 i) { return p->mKAlphaSels[i]; }
void fn_801729A4(J2DTevBlock8* p, u8 count) { p->J2DTevBlock8::setTevStageNum(count); }
u8 fn_801729AC(const J2DTevBlock8* p) { return p->J2DTevBlock8::getTevStageNum(); }
void fn_801729B4(J2DTevBlock8* p, u32 i, J2DTevStage stage) { p->mStages[i] = stage; }
J2DTevStage* fn_801729F0(J2DTevBlock8* p, u32 i) { return p->mStages + i; }
void fn_80172A04(J2DTevBlock8* p, u32 i, J2DTevSwapModeInfo info) { setTevSwapMode(p->mStages[i], info); }
void fn_80172A3C(J2DTevBlock8* p, u32 i, J2DTevSwapModeTable table) { p->mSwapModeTables[i] = table; }
J2DTevSwapModeTable* fn_80172A4C(J2DTevBlock8* p, u32 i) { return p->mSwapModeTables + i; }
void fn_80172A5C(J2DTevBlock8* p, u32 i, J2DIndTevStage stage) { p->mIndStages[i] = stage; }
J2DIndTevStage* fn_80172A70(J2DTevBlock8* p, u32 i) { return p->mIndStages + i; }
bool fn_80172A84(J2DTevBlock8* p, u32 i, const ResTIMG* image) { return p->insertTexture(i, image, nullptr); }
JUTTexture* fn_80172AB4(J2DTevBlock8* p, u32 i) { return p->J2DTevBlock8::getTexture(i); }
JUTPalette* fn_80172AD4(J2DTevBlock8* p, u32 i) { return p->J2DTevBlock8::getPalette(i); }
JUTFont* fn_80172AF4(J2DTevBlock8* p) { return p->mFont; }
void fn_80172AFC(J2DTevBlock8* p, u8 mask) { p->mUndeleteFlag &= mask; }
void fn_80172B0C(J2DTevBlock8* p) { p->J2DTevBlock8::setFontUndeleteFlag(); }

u32 fn_80172B18() { return JBT_Tev4; }
u32 fn_80172B24() { return 4; }
void fn_80172B2C(J2DTevBlock4* p, u32 i, u16 texNo) { p->mTexIndices[i] = texNo; }
u16 fn_80172B3C(const J2DTevBlock4* p, u32 i) { return p->mTexIndices[i]; }
void fn_80172B4C(J2DTevBlock4* p, u16 fontNo) { p->mFontNo = fontNo; }
u16 fn_80172B54(const J2DTevBlock4* p) { return p->mFontNo; }
void fn_80172B5C(J2DTevBlock4* p, u32 i, J2DTevOrder order) { p->mOrders[i] = order; }
J2DTevOrder* fn_80172B80(J2DTevBlock4* p, u32 i) { return p->mOrders + i; }
void fn_80172B94(J2DTevBlock4* p, u32 i, J2DGXColorS10 color) { p->mColors[i] = color; }
J2DGXColorS10* fn_80172BC0(J2DTevBlock4* p, u32 i) { return p->mColors + i; }
void fn_80172BD4(J2DTevBlock4* p, u32 i, JUtility::TColor color) { p->mKColors[i] = color; }
JUtility::TColor* fn_80172C00(J2DTevBlock4* p, u32 i) { return p->mKColors + i; }
void fn_80172C14(J2DTevBlock4* p, u32 i, u8 sel) { p->mKColorSels[i] = sel; }
u8 fn_80172C20(J2DTevBlock4* p, u32 i) { return p->mKColorSels[i]; }
void fn_80172C2C(J2DTevBlock4* p, u32 i, u8 sel) { p->mKAlphaSels[i] = sel; }
u8 fn_80172C38(J2DTevBlock4* p, u32 i) { return p->mKAlphaSels[i]; }
void fn_80172C44(J2DTevBlock4* p, u8 count) { p->J2DTevBlock4::setTevStageNum(count); }
u8 fn_80172C4C(const J2DTevBlock4* p) { return p->J2DTevBlock4::getTevStageNum(); }
void fn_80172C54(J2DTevBlock4* p, u32 i, J2DTevStage stage) { p->mStages[i] = stage; }
J2DTevStage* fn_80172C90(J2DTevBlock4* p, u32 i) { return p->mStages + i; }
void fn_80172CA4(J2DTevBlock4* p, u32 i, J2DTevSwapModeInfo info) { setTevSwapMode(p->mStages[i], info); }
void fn_80172CDC(J2DTevBlock4* p, u32 i, J2DTevSwapModeTable table) { p->mSwapModeTables[i] = table; }
J2DTevSwapModeTable* fn_80172CEC(J2DTevBlock4* p, u32 i) { return p->mSwapModeTables + i; }
void fn_80172CFC(J2DTevBlock4* p, u32 i, J2DIndTevStage stage) { p->mIndStages[i] = stage; }
J2DIndTevStage* fn_80172D10(J2DTevBlock4* p, u32 i) { return p->mIndStages + i; }
bool fn_80172D24(J2DTevBlock4* p, u32 i, const ResTIMG* image) { return p->insertTexture(i, image, nullptr); }
JUTTexture* fn_80172D54(J2DTevBlock4* p, u32 i) { return p->J2DTevBlock4::getTexture(i); }
JUTPalette* fn_80172D74(J2DTevBlock4* p, u32 i) { return p->J2DTevBlock4::getPalette(i); }
JUTFont* fn_80172D94(J2DTevBlock4* p) { return p->mFont; }
void fn_80172D9C(J2DTevBlock4* p, u8 mask) { p->mUndeleteFlag &= mask; }
void fn_80172DAC(J2DTevBlock4* p) { p->J2DTevBlock4::setFontUndeleteFlag(); }

u32 fn_80172DBC() { return JBT_Tev2; }
u32 fn_80172DC8() { return 2; }
void fn_80172DD0(J2DTevBlock2* p, u32 i, u16 texNo) { p->mTexIndices[i] = texNo; }
u16 fn_80172DE0(const J2DTevBlock2* p, u32 i) { return p->mTexIndices[i]; }
void fn_80172DF0(J2DTevBlock2* p, u16 fontNo) { p->mFontNo = fontNo; }
u16 fn_80172DF8(const J2DTevBlock2* p) { return p->mFontNo; }
void fn_80172E00(J2DTevBlock2* p, u32 i, J2DTevOrder order) { p->mOrders[i] = order; }
J2DTevOrder* fn_80172E24(J2DTevBlock2* p, u32 i) { return p->mOrders + i; }
void fn_80172E38(J2DTevBlock2* p, u32 i, J2DGXColorS10 color) { p->mColors[i] = color; }
J2DGXColorS10* fn_80172E64(J2DTevBlock2* p, u32 i) { return p->mColors + i; }
void fn_80172E78(J2DTevBlock2* p, u32 i, JUtility::TColor color) { p->mKColors[i] = color; }
JUtility::TColor* fn_80172EA4(J2DTevBlock2* p, u32 i) { return p->mKColors + i; }
void fn_80172EB8(J2DTevBlock2* p, u32 i, u8 sel) { p->mKColorSels[i] = sel; }
u8 fn_80172EC4(J2DTevBlock2* p, u32 i) { return p->mKColorSels[i]; }
void fn_80172ED0(J2DTevBlock2* p, u32 i, u8 sel) { p->mKAlphaSels[i] = sel; }
u8 fn_80172EDC(J2DTevBlock2* p, u32 i) { return p->mKAlphaSels[i]; }
void fn_80172EE8(J2DTevBlock2* p, u8 count) { p->J2DTevBlock2::setTevStageNum(count); }
u8 fn_80172EF0(const J2DTevBlock2* p) { return p->J2DTevBlock2::getTevStageNum(); }
void fn_80172EF8(J2DTevBlock2* p, u32 i, J2DTevStage stage) { p->mStages[i] = stage; }
J2DTevStage* fn_80172F34(J2DTevBlock2* p, u32 i) { return p->mStages + i; }
void fn_80172F48(J2DTevBlock2* p, u32 i, J2DTevSwapModeInfo info) { setTevSwapMode(p->mStages[i], info); }
void fn_80172F80(J2DTevBlock2* p, u32 i, J2DTevSwapModeTable table) { p->mSwapModeTables[i] = table; }
J2DTevSwapModeTable* fn_80172F90(J2DTevBlock2* p, u32 i) { return p->mSwapModeTables + i; }
void fn_80172FA0(J2DTevBlock2* p, u32 i, J2DIndTevStage stage) { p->mIndStages[i] = stage; }
J2DIndTevStage* fn_80172FB4(J2DTevBlock2* p, u32 i) { return p->mIndStages + i; }
bool fn_80172FC8(J2DTevBlock2* p, u32 i, const ResTIMG* image) { return p->insertTexture(i, image, nullptr); }
JUTTexture* fn_80172FF8(J2DTevBlock2* p, u32 i) { return p->J2DTevBlock2::getTexture(i); }
JUTPalette* fn_80173018(J2DTevBlock2* p, u32 i) { return p->J2DTevBlock2::getPalette(i); }
JUTFont* fn_80173038(J2DTevBlock2* p) { return p->mFont; }
void fn_80173040(J2DTevBlock2* p, u8 mask) { p->mUndeleteFlag &= mask; }
void fn_80173050(J2DTevBlock2* p) { p->J2DTevBlock2::setFontUndeleteFlag(); }

u32 fn_80173060() { return JBT_Tev1; }
u32 fn_8017306C() { return 1; }
void fn_80173074(J2DTevBlock1* p, u32 i, u16 texNo) { p->mTexIndices[i] = texNo; }
u16 fn_80173084(const J2DTevBlock1* p, u32 i) { return p->mTexIndices[i]; }
void fn_80173094(J2DTevBlock1* p, u16 fontNo) { p->mFontNo = fontNo; }
u16 fn_8017309C(const J2DTevBlock1* p) { return p->mFontNo; }
void fn_801730A4(J2DTevBlock1* p, u32 i, J2DTevOrder order) { p->mOrders[i] = order; }
J2DTevOrder* fn_801730C8(J2DTevBlock1* p, u32 i) { return p->mOrders + i; }
void fn_801730DC(J2DTevBlock1* p, u32 i, J2DGXColorS10 color) { p->mColors[i] = color; }
J2DGXColorS10* fn_80173108(J2DTevBlock1* p, u32 i) { return p->mColors + i; }
void fn_8017311C(J2DTevBlock1* p, u32 i, JUtility::TColor color) { p->mKColors[i] = color; }
JUtility::TColor* fn_80173148(J2DTevBlock1* p, u32 i) { return p->mKColors + i; }
void fn_8017315C(J2DTevBlock1* p, u32 i, u8 sel) { p->mKColorSels[i] = sel; }
u8 fn_80173168(J2DTevBlock1* p, u32 i) { return p->mKColorSels[i]; }
void fn_80173174(J2DTevBlock1* p, u32 i, u8 sel) { p->mKAlphaSels[i] = sel; }
u8 fn_80173180(J2DTevBlock1* p, u32 i) { return p->mKAlphaSels[i]; }
void fn_8017318C(J2DTevBlock1* p, u8 count) { p->J2DTevBlock1::setTevStageNum(count); }
u8 fn_80173190(const J2DTevBlock1* p) { return p->J2DTevBlock1::getTevStageNum(); }
void fn_80173198(J2DTevBlock1* p, u32 i, J2DTevStage stage) { p->mStages[i] = stage; }
J2DTevStage* fn_801731D4(J2DTevBlock1* p, u32 i) { return p->mStages + i; }
void fn_801731E8(J2DTevBlock1* p, u32 i, J2DTevSwapModeInfo info) { setTevSwapMode(p->mStages[i], info); }
void fn_80173220(J2DTevBlock1* p, u32 i, J2DTevSwapModeTable table) { p->mSwapModeTables[i] = table; }
J2DTevSwapModeTable* fn_80173230(J2DTevBlock1* p, u32 i) { return p->mSwapModeTables + i; }
void fn_80173240(J2DTevBlock1* p, u32 i, J2DIndTevStage stage) { p->mIndStages[i] = stage; }
J2DIndTevStage* fn_80173254(J2DTevBlock1* p, u32 i) { return p->mIndStages + i; }
bool fn_80173268(J2DTevBlock1* p, u32 i, const ResTIMG* image) { return p->insertTexture(i, image, nullptr); }
JUTTexture* fn_80173298(J2DTevBlock1* p, u32 i) { return p->J2DTevBlock1::getTexture(i); }
JUTPalette* fn_801732B8(J2DTevBlock1* p, u32 i) { return p->J2DTevBlock1::getPalette(i); }
JUTFont* fn_801732D8(J2DTevBlock1* p) { return p->mFont; }
void fn_801732E0(J2DTevBlock1* p, u8 mask) { p->mUndeleteFlag &= mask; }
void fn_801732F0(J2DTevBlock1* p) { p->J2DTevBlock1::setFontUndeleteFlag(); }
}

extern "C" void fn_80173300(void)
{
}

extern "C" void fn_80173304(void)
{
}

extern "C" void fn_80173308(void)
{
}

extern "C" void fn_8017330C(void)
{
}

extern "C" void fn_80173310(void)
{
}

extern "C" void fn_80173314(void)
{
}

extern "C" void fn_80173318(void) {
}

extern "C" void fn_8017331C(void) {}

extern "C" void fn_80173320(void) {}

extern "C" void fn_80173324(void) {}

extern "C" void fn_80173328(void) {}

extern "C" int fn_8017332C()
{
	return 0;
}

extern "C" int fn_80173334()
{
	return 0;
}

extern "C" int fn_8017333C()
{
	return 0;
}

extern "C" int fn_80173344()
{
	return 0;
}

extern "C" int fn_8017334C()
{
	return 0;
}

extern "C" int fn_80173354()
{
	return 0;
}

extern "C" int fn_8017335C()
{
	return 0;
}

extern "C" int fn_80173364()
{
	return 0;
}

extern "C" int fn_8017336C()
{
	return 0;
}

extern "C" int fn_80173374()
{
	return 0;
}

extern "C" int fn_8017337C()
{
	return 0;
}

extern "C" void fn_80173384(void)
{
}

extern "C" void fn_80173388(void) {}

extern "C" void fn_8017338C(void) {}

extern "C" void* fn_80174BB8(void*, u32);
extern "C" void* fn_80174BA0(void*, u32);
extern "C" void* fn_80174B88(void*, u32);
extern "C" void* fn_80174B70(void*, u32);
extern "C" void* fn_80174B58(void*, u32);
extern "C" void* fn_80174B40(void*, u32);
extern "C" void* fn_80174B28(void*, u32);
extern "C" void* fn_80174B10(void*, u32);
extern "C" void* fn_80174AF8(void*, u32);
extern "C" void* fn_80174AE0(void*, u32);
extern "C" void* fn_80174AC8(void*, u32);
extern "C" void* fn_80174AB0(void*, u32);
extern "C" void* fn_80174A98(void*, u32);
extern "C" void* fn_80174A80(void*, u32);
extern "C" void* fn_80174A68(void*, u32);
extern "C" void* fn_80174A50(void*, u32);
#pragma push
#pragma scheduling on
extern "C" J2DMaterialFactory* fn_80173390(J2DMaterialFactory* self, const J2DMaterialBlock& block) {
    self->_00 = block._08;
    self->mMaterialInitData = (J2DMaterialInitData*)fn_80174BB8((void*)&block, block.mMatInitDataOffset);
    self->mMatIndexTable = (u16*)fn_80174BA0((void*)&block, block.mMatIndexTableOffset);
    if (block.mIndInitDataOffset && block.mIndInitDataOffset - block._14 > 4) {
        self->mIndInitData = (J2DIndInitData*)fn_80174B88((void*)&block, block.mIndInitDataOffset);
    } else {
        self->mIndInitData = nullptr;
    }
    self->mCullMode = (GXCullMode*)fn_80174B70((void*)&block, block.mCullModeOffset);
    self->mMatColor = (GXColor*)fn_80174B58((void*)&block, block.mMatColorOffset);
    self->mColorChanNum = (u8*)fn_80174B40((void*)&block, block.mColorChanNumOffset);
    self->mColorChanInfo = (J2DColorChanInfo*)fn_80174B28((void*)&block, block.mColorChanInfoOffset);
    self->mTexGenNum = (u8*)fn_80174B40((void*)&block, block.mTexGenNumOffset);
    self->mTexCoordInfo = (J2DTexCoordInfo*)fn_80174B10((void*)&block, block.mTexCoordInfoOffset);
    self->mTexMtxInfo = (J2DTexMtxInfo*)fn_80174AF8((void*)&block, block.mTexMtxInfoOffset);
    self->mTexNo = (u16*)fn_80174BA0((void*)&block, block.mTexNoOffset);
    self->mFontNo = (u16*)fn_80174BA0((void*)&block, block.mFontNoOffset);
    self->mTevOrderInfo = (J2DTevOrderInfo*)fn_80174AE0((void*)&block, block.mTevOrderInfoOffset);
    self->mTevColor = (GXColorS10*)fn_80174AC8((void*)&block, block.mTevColorOffset);
    self->mTevKColor = (GXColor*)fn_80174B58((void*)&block, block.mTevKColorOffset);
    self->mTevStageNum = (u8*)fn_80174B40((void*)&block, block.mTevStageNumOffset);
    self->mTevStageInfo = (J2DTevStageInfo*)fn_80174AB0((void*)&block, block.mTevStageInfoOffset);
    self->mTevSwapInfo = (J2DTevSwapModeInfo*)fn_80174A98((void*)&block, block.mTevSwapInfoOffset);
    self->mTevSwapTableInfo = (J2DTevSwapModeTableInfo*)fn_80174A80((void*)&block, block.mTevSwapTableInfoOffset);
    self->mAlphaCompInfo = (J2DAlphaCompInfo*)fn_80174A68((void*)&block, block.mAlphaCompInfoOffset);
    self->mBlendInfo = (J2DBlendInfo*)fn_80174A50((void*)&block, block.mBlendInfoOffset);
    self->mDither = (u8*)fn_80174B40((void*)&block, block.mDitherOffset);
    return self;
}
#pragma pop
extern u32 lbl_80301AF0;
extern "C" u32 lbl_80301AF0;
extern "C" void fn_80173F24(Rgba4_80166424* dst, u8* src, s32 i, s32 j) {
    u32 tmp = lbl_80301AF0;
    Rgba4_80166424 d = *(Rgba4_80166424*)&tmp;
    u16 v = ((u16*)*(u8**)(src + 8))[i];
    u16 w = *(u16*)(*(u8**)(src + 4) + v * 0xe8 + 8 + j * 2);
    if (w != 0xffff) {
        u32 t = ((u32*)*(u8**)(src + 0x10))[w];
        *dst = *(Rgba4_80166424*)&t;
        return;
    }
    *(u32*)dst = *(u32*)&d;
}

extern "C" int fn_80173FC0(int p, int i)
{
	u8 b = *(u8*)(*(int*)(p + 4) + (*(u16*)(*(int*)(p + 8) + i * 2)) * 0xe8 + 2);
	if (b != 0xff) {
		return *(u8*)(*(int*)(p + 0x14) + b);
	}
	return 0;
}

extern u8 lbl_80301AD8;
extern "C" void fn_80173FF8(u16* out, int p, int i, int j)
{
	u16 v = *(u16*)(*(int*)(p + 4) + (*(u16*)(*(int*)(p + 8) + i * 2)) * 0xe8 + 0xc + j * 2);
	if (v != 0xffff) {
		*out = *(u8*)(*(int*)(p + 0x18) + (u32)v * 4 + 1);
		return;
	}
	*out = *(u8*)((u8*)&lbl_80301AD8 + 1);
}

extern "C" int fn_8017404C(int p, int i)
{
	u8 b = *(u8*)(*(int*)(p + 4) + (*(u16*)(*(int*)(p + 8) + i * 2)) * 0xe8 + 3);
	if (b != 0xff) {
		return *(u8*)(*(int*)(p + 0x1c) + b);
	}
	return 0;
}

extern const u8 lbl_80202218[];
extern "C" void fn_80174084(u8* p, u8* s, u32 a, u32 b) {
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u16* tbl = (u16*)(*(u8**)(s + 4) + row * 0xe8 + 0x14);
    u16 idx = tbl[b];
    if (idx != 0xffff) {
        u8* t = *(u8**)(s + 0x20) + idx * 4;
        p[0] = t[0];
        p[1] = t[1];
        p[2] = t[2];
    } else {
        p[0] = lbl_80202218[0];
        p[1] = lbl_80202218[1];
        p[2] = lbl_80202218[2];
    }
}

extern "C" u8 fn_801741E4(u8* p, s32 idx)
{
    u16* ids = *(u16**)(p + 8);
    u8* tbl = *(u8**)(p + 4);
    u8 v = *(tbl + (ids[idx] * 0xe8 + 1));
    if (v != 0xff) {
        u32* arr = *(u32**)(p + 0x30);
        return arr[v];
    }
    return 0xff;
}

extern "C" u16 fn_80174224(u8* s, u32 a, u32 b) {
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u16* tbl = (u16*)(*(u8**)(s + 4) + row * 0xe8 + 0x38);
    u16 idx = tbl[b];
    if (idx != 0xffff) {
        return ((u16*)*(u8**)(s + 0x28))[idx];
    }
    return 0xffff;
}

extern "C" u16 fn_8017426C(u8* s, u32 a) {
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u16 idx = *(u16*)(*(u8**)(s + 4) + row * 0xe8 + 0x48);
    if (idx != 0xffff) {
        return ((u16*)*(u8**)(s + 0x2c))[idx];
    }
    return 0xffff;
}

extern "C" u8 lbl_80301AB0[4];
extern "C" void fn_801742AC(u8* p, u8* s, u32 a, u32 b) {
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u16* tbl = (u16*)(*(u8**)(s + 4) + row * 0xe8 + 0x72);
    u16 idx = tbl[b];
    if (idx != 0xffff) {
        u8* t = *(u8**)(s + 0x34) + idx * 4;
        p[0] = t[0];
        p[1] = t[1];
        p[2] = t[2];
    } else {
        p[0] = lbl_80301AB0[0];
        p[1] = lbl_80301AB0[1];
        p[2] = lbl_80301AB0[2];
    }
}

extern "C" void fn_80174320(s16* out, u8* p, u32 index, u32 subindex) {
    s16 fallback[4];
    u16* table = *(u16**)(p + 8);
    u8* base = *(u8**)(p + 4);
    *(u32*)fallback = lbl_80302388;
    *(u32*)(fallback + 2) = lbl_8030238C;
    u16 uVar1 = *(u16*)(base + (table[index] * 0xe8 + 0x92 + subindex * 2));
    if (uVar1 != 0xffff) {
        s16* entry = (s16*)(*(u8**)(p + 0x38) + uVar1 * 8);
        out[0] = entry[0];
        out[1] = entry[1];
        out[2] = entry[2];
        out[3] = entry[3];
    } else {
        out[0] = fallback[0];
        out[1] = fallback[1];
        out[2] = fallback[2];
        out[3] = fallback[3];
    }
}

extern "C" void fn_801743B8(u32* out, u8* p, u32 index, u32 subindex) {
    u16* table = *(u16**)(p + 8);
    u8* base = *(u8**)(p + 4);
    u16 uVar1 = *(u16*)(base + (table[index] * 0xe8 + 0x4a + subindex * 2));
    if (uVar1 != 0xffff) {
        *out = *(u32*)(*(u8**)(p + 0x3c) + (u16)uVar1 * 4);
    } else {
        *out = lbl_80301AF4;
    }
}

extern "C" u8 fn_80174454(u8* param_1, u32 param_2) {
    u8* base = *(u8**)(param_1 + 4);
    u16* table = *(u16**)(param_1 + 8);
    u32 off = table[param_2] * 0xe8;
    u8 bVar1 = base[off + 4];
    if (bVar1 != 0xff) {
        return (*(u8**)(param_1 + 0x40))[bVar1];
    }
    return 0xff;
}

extern "C" void fn_8017448C(u8* p, u8* s, u32 a, u32 b) {
    u16* table = *(u16**)(s + 8);
    u16 row = table[a];
    u16* tbl = (u16*)(*(u8**)(s + 4) + row * 0xe8 + 0x9a);
    u16 idx = tbl[b];
    if (idx != 0xffff) {
        fn_801749F0(p, *(u8**)(s + 0x44) + idx * 0x14);
    } else {
        fn_801721FC(p);
    }
}

extern "C" u8 lbl_80301ACC[4];
extern "C" void fn_801744EC(u8* p, u8* s, u32 a, u32 b) {
    u16 row = ((u16*)*(u8**)(s + 8))[a];
    u16* tbl = (u16*)(*(u8**)(s + 4) + row * 0xe8 + 0xda);
    u16 idx = tbl[b];
    if (idx != 0xffff) {
        u8* t = *(u8**)(s + 0x4c) + idx * 4;
        p[0] = ((u8)t[0] << 6) + ((u8)t[1] << 4) + ((u8)t[2] << 2) + (u8)t[3];
    } else {
        p[0] = ((u8)lbl_80301ACC[0] << 6) + ((u8)lbl_80301ACC[1] << 4) + ((u8)lbl_80301ACC[2] << 2) + (u8)lbl_80301ACC[3];
    }
}

extern "C" void* fn_801749F0(void* p, void* q);
extern "C" u8 lbl_80301AB4[];
extern "C" u8 lbl_80301AC8[2];
extern "C" u8 fn_80174588(u8* p, u32 n) {
    if (*(u8**)(p + 0xc) != nullptr && (*(u8**)(p + 0xc))[n * 0x128] == 1) {
        return (*(u8**)(p + 0xc))[n * 0x128 + 1];
    }
    return 0;
}

extern "C" void fn_801745B8(u8* out, u8* p, u32 index, u32 subindex) {
    u8 fallback[2];
    fallback[0] = lbl_80301AB4[0];
    fallback[1] = lbl_80301AB4[1];
    u8* data = *(u8**)(p + 0xc);
    if (data != nullptr && data[index * 0x128] == 1) {
        u8* entry = data + index * 0x128 + subindex * 2 + 4;
        out[0] = entry[0];
        out[1] = entry[1];
    } else {
        *(u16*)out = *(u16*)fallback;
    }
}

extern "C" Rec_80174620 fn_80174620(Owner_80174620* owner, int slot, int idx) {
    Rec_80174620 def = lbl_8020225C;
    Slot_80174620* slots = owner->slots;
    if (slots != nullptr) {
        Slot_80174620* s = &slots[slot];
        if (s->active == 1) {
            return s->recs[idx];
        }
    }
    return def;
}

extern "C" const J2DIndTevStageInfo lbl_8020228C;
extern "C" J2DIndTevStage fn_8017470C(u8* self, int index, int stage) {
    J2DIndInitData* data = *(J2DIndInitData**)(self + 0xc);
    J2DIndTevStage fallback(lbl_8020228C);
    J2DIndInitData* entry;
    if (data && (entry = data + index)->mUseData == 1) {
        return *(J2DIndTevStageInfo*)((u8*)entry + (u16)(stage * 12 + 0x68));
    }
    return fallback;
}

extern "C" void fn_80174858(Unk80174858Pair* out, void* ptr, u32 index, u32 subindex) {
    Unk80174858Pair fallback;
    fallback.x = lbl_80301AC0[0];
    fallback.y = lbl_80301AC0[1];
    u8* data = *(u8**)((u8*)ptr + 0xc);
    if (data != nullptr && data[index * 0x128] == 1) {
        Unk80174858Pair* entry = (Unk80174858Pair*)(data + index * 0x128 + subindex * 2 + 0x60);
        out->x = entry->x;
        out->y = entry->y;
    } else {
        *(u16*)out = *(u16*)&fallback;
    }
}

extern "C" u16 lbl_80301ADE;
extern "C" void fn_801748C0(u16* out, void* ptr, u32 index) {
    u8* data = *(u8**)((u8*)ptr + 4);
    u16* indices = *(u16**)((u8*)ptr + 8);
    u16 value = *(u16*)(data + indices[index] * 0xe8 + 0xe2);
    if (value != 0xffff) {
        u8* entry = *(u8**)((u8*)ptr + 0x50) + (u16)value * 8;
        out[0] = ((u8)entry[0] << 5 | (u8)entry[2] << 3) | entry[3];
        ((u8*)out)[2] = entry[1];
        ((u8*)out)[3] = entry[4];
    } else {
        out[0] = lbl_80301ADE;
        ((u8*)out)[2] = 0;
        ((u8*)out)[3] = 0;
    }
}

extern "C" void* fn_801749F0(void* param_1, void* param_2) {
    u8* p = (u8*)param_1;
    void fn_80172264(void* p, char* q);
    fn_80172264(param_1, (char*)param_2);
    p[7] = (p[7] & ~0x0c) | (((u8)lbl_80301AC8[1]) << 2);
    p[7] = (p[7] & ~3) | lbl_80301AC8[0];
    return param_1;
}

extern "C" void* fn_80174A50(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174A68(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174A80(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174A98(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174AB0(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174AC8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174AE0(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174AF8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174B10(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174B28(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174B40(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174B58(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174B70(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174B88(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174BA0(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* fn_80174BB8(void* base, u32 offset) {
    if (offset == 0) return nullptr;
    return (u8*)base + offset;
}

extern "C" void* lbl_802FF690;
extern "C" void* fn_80174E9C(void* param_1);
extern "C" void fn_80174F08(u8* p);
extern "C" void fn_80174FA0(void* param_1, f32 param_2, f32 param_3);
extern "C" void fn_80176294(void*);

extern void* lbl_80298C5C[];
extern "C" void* fn_80174C64(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80298C5C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80174CAC(J2DPrint* self, JUTFont* font, f32 width, f32 height,
                            JUtility::TColor charColor, JUtility::TColor gradColor,
                            JUtility::TColor blackColor, JUtility::TColor whiteColor,
                            bool doUseFontHeight) {
    if (!lbl_802FF690) {
        fn_80174E9C((void*)0x400);
    }
    self->mFont = font;
    self->mFontScaleX = width;
    self->mFontScaleY = 32.0f;
    if (self->mFont) {
        self->mFontScaleY = (!doUseFontHeight) ? height : self->mFont->getLeading();
    }
    self->mIsGradient = true;
    fn_80174FA0(self, 0.0f, 0.0f);
    self->mCharColor = charColor;
    self->mGradientColor = gradColor;
    self->mColorBlack = blackColor;
    self->mColorWhite = whiteColor;
    if (!self->mFont) {
        self->mFontWidth = 80;
    } else {
        self->mFontWidth = self->mFont->getWidth() * 4;
    }
    if (self->mFont) {
        fn_80174F08((u8*)self);
        self->mFont->setGX(self->mColorBlack, self->mColorWhite);
    }
    fn_80176294(self);
}
#pragma pop

extern "C" void* JKRHeap_sSystemHeap;
extern "C" void* lbl_802FF690;
extern "C" void* lbl_802FF698;
extern "C" u8 lbl_802FF694;
extern "C" int fn_8015AAB0(void*, void*, int);
extern "C" void* fn_80174E9C(void* param_1) {
    void* old = lbl_802FF690;
    if (lbl_802FF694 != 0) {
        fn_8015AB1C(lbl_802FF690);
    }
    lbl_802FF690 = (void*)fn_8015AAB0(param_1, JKRHeap_sSystemHeap, 0);
    lbl_802FF698 = param_1;
    lbl_802FF694 = 1;
    return old;
}

extern "C" void fn_80174F08(u8* p)
{
    if (*(VObj_80174F08**)(p + 4) != 0) {
        *(f32*)(p + 0x50) = (f32)(*(VObj_80174F08**)(p + 4))->vf10();
        *(f32*)(p + 0x54) = (f32)(*(VObj_80174F08**)(p + 4))->vf11();
    }
}

extern "C" void fn_80174FA0(void* param_1, f32 param_2, f32 param_3)
{
	f32 c;
	*(f32*)((u8*)param_1 + 0x24) = param_2;
	c = lbl_80301AF8;
	*(f32*)((u8*)param_1 + 0x28) = param_3;
	*(f32*)((u8*)param_1 + 0x2c) = param_2;
	*(f32*)((u8*)param_1 + 0x30) = param_3;
	*(f32*)((u8*)param_1 + 0x34) = c;
}

extern "C" u8 lbl_802FF69C;
extern "C" void fn_80176294(void*);
extern "C" int fn_801E4334(void*, u32, const char*, va_list);
extern "C" f32 fn_80175400(void*, const void*, int, int, u16*, f32*, u8, int);
extern "C" f32 fn_80174FBC(u8* self, f32 x, f32 y, u8 alpha, const char* fmt, ...) {
    va_list args;
    f32 size[2];
    *(f32*)(self + 0x24) = x;
    *(f32*)(self + 0x28) = y;
    *(f32*)(self + 0x2c) = x;
    *(f32*)(self + 0x30) = y;
    *(f32*)(self + 0x34) = 0.0f;
    va_start(args, fmt);
    fn_80176294(self);
    int len = fn_801E4334(lbl_802FF690, (u32)lbl_802FF698, fmt, args);
    va_end(args);
    if (len < 0) {
        return 0.0f;
    }
    if (len >= (u32)lbl_802FF698) {
        lbl_802FF69C = 1;
        len = (u32)lbl_802FF698 - 1;
    }
    fn_80175400(self, lbl_802FF690, len, 0x7fffffff, 0, size, alpha, 1);
    return size[0];
}

#pragma opt_reorder off
extern "C" void fn_801750DC(J2DPrint* self, const char* str, f32 width, f32 height,
                           J2DTextBoxHBinding hbind, J2DTextBoxVBinding vbind, f32 x, f32 y, u8 alpha) {
    u16 lines[257];
    f32 size[2];
    if (!self->mFont) {
        return;
    }
    fn_80176294(self);
    self->mPositionX = self->mCursorX;
    self->mPositionY = self->mCursorY;
    u32 len = strlen(str);
    if (len >= (u32)lbl_802FF698) {
        lbl_802FF69C = 1;
        len = (u32)lbl_802FF698 - 1;
    }
    f32 used = fn_80175400(self, str, len, (int)width, lines, size, alpha, 0);
    f32 scale = self->mGlyphHeight / self->mFont->getCellHeight();
    f32 ascent = self->mFont->getAscent() * scale;
    used += ascent;
    switch (vbind) {
    case 2: break;
    case 1: y += (int)(height - used - 0.5f); break;
    case 0: y += (int)(height - used - 0.5f) / 2; break;
    }
    u16* line;
    u16 w;
    for (line = lines; (w = *line) != 0xffff; ++line) {
        switch (hbind) {
        case 2: *line = 0; break;
        case 1: *line = (int)(width - w); break;
        case 0: *line = (int)((width - w) * 0.5f); break;
        }
    }
    fn_80176294(self);
    self->mCursorX += x;
    self->mCursorY += y + ascent;
    self->mPositionX = self->mCursorX;
    self->mPositionY = self->mCursorY;
    fn_80175400(self, str, len, (int)width, lines, size, alpha, 1);
}
#pragma opt_reorder reset
extern "C" void fn_80175BC4(J2DPrint* self, int code) {
    switch (code) {
    case 8: // backspace
        self->mCursorX -= self->mRotation;
        self->mRotation = 0.0f;
        break;
    case 9: // tab
        if (self->mActiveFontWidth > 0) {
            f32 oldX = self->mCursorX;
            self->mCursorX = (f32)(self->mActiveFontWidth + self->mActiveFontWidth * ((int)oldX / self->mActiveFontWidth));
            self->mRotation = self->mCursorX - oldX;
        }
        break;
    case 10: // line feed
        self->mRotation = 0.0f;
        self->mCursorX = self->mPositionX;
        self->mCursorY += self->mActiveScaleY;
        break;
    case 13: // carriage return
        self->mRotation = 0.0f;
        self->mCursorX = self->mPositionX;
        break;
    case 28: // cursor right
        self->mCursorX += 1.0f;
        break;
    case 29: // cursor left
        self->mCursorX -= 1.0f;
        break;
    case 30: // cursor up
        self->mCursorY -= 1.0f;
        break;
    case 31: // cursor down
        self->mCursorY += 1.0f;
        break;
    }
}

extern "C" void fn_80176294(void* param_1)
{
	u8* p = (u8*)param_1;
	*(u8*)(p + 0x8) = *(u8*)(p + 0x40);
	*(u8*)(p + 0x9) = *(u8*)(p + 0x41);
	*(u8*)(p + 0xa) = *(u8*)(p + 0x42);
	*(u8*)(p + 0xb) = *(u8*)(p + 0x43);
	*(u8*)(p + 0xc) = *(u8*)(p + 0x44);
	*(u8*)(p + 0xd) = *(u8*)(p + 0x45);
	*(u8*)(p + 0xe) = *(u8*)(p + 0x46);
	*(u8*)(p + 0xf) = *(u8*)(p + 0x47);
	*(f32*)(p + 0x10) = *(f32*)(p + 0x48);
	*(f32*)(p + 0x14) = *(f32*)(p + 0x4c);
	*(u8*)(p + 0x22) = *(u8*)(p + 0x5a);
	*(s16*)(p + 0x20) = *(s16*)(p + 0x58);
	*(f32*)(p + 0x18) = *(f32*)(p + 0x50);
	*(f32*)(p + 0x1c) = *(f32*)(p + 0x54);
}

extern "C" s32 fn_801E6878(const char* str, char** endPtr, int base);
extern "C" u32 fn_801E6980(const char* str, char** endPtr, int base);
extern "C" s32 fn_80176308(void* self, const u8** strPtr, s32 min, s32 max, int base) {
    const u8* inputStr = *strPtr;

    if (inputStr[0] != '[') {
        return min;
    }

    (*strPtr)++;

    s32 value = 0;
    char* endStr;

    if (base == 10) {
        value = fn_801E6878((const char*)*strPtr, &endStr, base);
    } else if (base == 16) {
        value = fn_801E6980((const char*)*strPtr, &endStr, base);

        if ((u32)endStr - (u32)*strPtr != 8) {
            if ((u32)endStr - (u32)*strPtr == 6) {
                value = (value << 8) | 0xFF;
            } else {
                *strPtr = inputStr;
                return max;
            }
        }
    }

    if (endStr[0] != ']') {
        *strPtr = inputStr;
        return max;
    }

    if ((char*)*strPtr == (char*)endStr) {
        *strPtr = (const u8*)endStr + 1;
        return min;
    }

    *strPtr = (const u8*)endStr + 1;
    return value;
}

extern "C" f32 fn_8017641C(void* self, const u8** strPtr, f32 min, f32 max, int base) {
    const u8* inputStr = *strPtr;

    if (inputStr[0] != '[') {
        return min;
    }

    (*strPtr)++;

    s32 value = 0;
    char* endStr;

    if (base == 10) {
        value = fn_801E6878((const char*)*strPtr, &endStr, base);
    } else if (base == 16) {
        value = fn_801E6980((const char*)*strPtr, &endStr, base);

        if ((u32)endStr - (u32)*strPtr != 8) {
            if ((u32)endStr - (u32)*strPtr == 6) {
                value = (value << 8) | 0xFF;
            } else {
                *strPtr = inputStr;
                return max;
            }
        }
    }

    if (endStr[0] != ']') {
        *strPtr = inputStr;
        return max;
    }

    if ((char*)*strPtr == (char*)endStr) {
        *strPtr = (const u8*)endStr + 1;
        return min;
    }

    *strPtr = (const u8*)endStr + 1;
    return value;
}

extern "C" void fn_80166C70(void* p);
// JSUTree<T>::JSUTree(T* owner): the list of children, then the link in the parent's list
struct NaviJSUTree {
    /* 0x00 */ u8 list[0xc];
    /* 0x0C */ u32 link[4];
};
// Constructs the JSUTree member of `owner` at `offset`
inline void NaviJSUTreeConstruct(void* owner, u32 offset) {
    u8* tree = (u8*)owner + offset;
    fn_80166C70(tree);
    fn_80166B58((u32*)(tree + 0xc), (u32)owner);
}
// The members of J2DPane its stream constructor sets
struct NaviJ2DPaneBase {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x4[4];
    /* 0x08 */ u32 bloBlockType;
    /* 0x0C */ u8 unk_0xC[0xd0];
    /* 0xDC */ NaviJSUTree tree;
    /* 0xF8 */ void* transform;
};
extern "C" void* fn_80176550(void* param_1)
{
	u8* sub;
	u8* self = (u8*)param_1;
	sub = self + 0xdc;
	*(void**)self = (void*)lbl_80298C88;
	fn_80166C70(sub);
	fn_80166B58((u32*)(sub + 0xc), (u32)self);
	*(u32*)(self + 0xf8) = 0;
	*(u32*)(self + 0x8) = 0x50414e31;
	*(u8*)(self + 0xb0) = 1;
	*(u32*)(self + 0x14) = 0;
	*(u32*)(self + 0x10) = 0;
	*(u32*)(self + 0x1c) = 0;
	*(u32*)(self + 0x18) = 0;
	*(f32*)(self + 0x20) = lbl_80301B20;
	*(f32*)(self + 0x24) = lbl_80301B20;
	*(f32*)(self + 0x28) = lbl_80301B20;
	*(f32*)(self + 0x2c) = lbl_80301B20;
	fn_80176610(self);
	fn_80176E24(self, 0);
	((UnkVObj_80166424*)self)->vf9();
	return self;
}

extern f32 lbl_80301B20;
extern f32 lbl_80301B24;
extern "C" void fn_80176610(void* p_self)
{
    u32* self = (u32*)p_self;
    u8* b = (u8*)p_self;
    f32 f0 = lbl_80301B24;
    f32 f1 = lbl_80301B20;

    *(u16*)(b + 0x4) = 0xffff;
    ((f32*)self)[0x2e] = f1;
    ((f32*)self)[0x2f] = f1;
    ((f32*)self)[0x30] = f1;
    ((f32*)self)[0x31] = f1;
    ((f32*)self)[0x32] = f1;
    b[0xb7] = 0;
    b[0xb6] = 0x7a;
    ((f32*)self)[0x33] = f0;
    ((f32*)self)[0x34] = f0;
    b[0xb1] = 0;
    b[0xb2] = 0xff;
    b[0xb4] = 1;
    b[0xb3] = 0xff;
    b[0xb5] = 0;
    ((void (*)(void*))((u32**)self)[0][11])(p_self);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_80176698(void* p_self, void* p_other, u8 b, u32 r6, u32 c, u32 d, f32* f)
{
    u32* self = (u32*)p_self;
    u8* sub = (u8*)p_self + 0xdc;
    *(void**)p_self = lbl_80298C88;
    fn_80166C70(sub);
    fn_80166B58((u32*)(sub + 0xc), (u32)p_self);
    self[0x3e] = 0;
    ((void (*)(J2DPane*, J2DPane*, bool, u64, const JGeometry::TBox2f&))fn_80176728)((J2DPane*)p_self, (J2DPane*)p_other, b, ((u64)c << 32) | d, *(const JGeometry::TBox2f*)f);
    return p_self;
}

extern "C" void fn_80176728(J2DPane* self, J2DPane* parent, bool isVisible, u64 tag, const JGeometry::TBox2f& box) {
    struct TreeHelper {
        static inline void appendChild(JSUTree<J2DPane>* list, JSUTree<J2DPane>* child) {
            JSUPtrList_append(list, (JSUPtrLink*)child);
        }
    };
    self->mBloBlockType = 'PAN1';
    self->mIsVisible = isVisible;
    self->mTag = tag;
    self->mMessageID = 0;
    self->mBounds.set(box);
    if (parent) {
        TreeHelper::appendChild(&parent->mTree, &self->mTree);
    }

    self->mAnimPaneIndex = -1;
    self->mAngleX = 0.0f;
    self->mAngleY = 0.0f;
    self->mAngleZ = 0.0f;
    self->mAnchorPoint.set(0.0f, 0.0f);
    self->mBasePosition = J2DPOS_TopLeft;
    self->mRotationAxis = J2DROTATE_Z;
    self->mScale.x = 1.0f;
    self->mScale.y = 1.0f;
    self->mCullMode = GX_CULL_NONE;
    self->mAlpha = 255;
    self->mIsInfluencedAlpha = true;
    self->mColorAlpha = 255;
    self->mIsConnected = 0;
    self->calcMtx();

    fn_80176E24(self, (int)parent);
    self->calcMtx();
}

#pragma use_lmw_stmw off
extern "C" void* fn_80176848(void* p_self, u32 unused, u32 a, u32 b, u32 c)
{
    u32* self = (u32*)p_self;
    u8* sub = (u8*)p_self + 0xdc;
    *(void**)p_self = lbl_80298C88;
    fn_80166C70(sub);
    fn_80166B58((u32*)(sub + 0xc), (u32)p_self);
    self[0x3e] = 0;
    fn_801768C8(p_self, a, b, c);
    return p_self;
}

extern "C" void fn_80167298(UnkVObj_801670D0* input, void* buf, s32 size);
extern "C" void fn_80167354(UnkVObj_801670D0* input, s32 offset, s32 origin);
extern "C" void fn_80176AE4(void* self, void* parent, UnkVObj_801670D0* input);
extern "C" void fn_801784B0(void* self, void* parent, UnkVObj_801670D0* input);
extern "C" void* fn_801769BC(u8* self, void* parent, UnkVObj_801670D0* input, u8 version)
{
    struct Header {
        u32 blockType;
        s32 blockLength;
    };
    u8* tree = self + 0xdc;
    *(void**)self = lbl_80298C88;
    fn_80166C70(tree);
    fn_80166B58((u32*)(tree + 0xc), (u32)self);
    *(u32*)(self + 0xf8) = 0;
    if (version == 0) {
        Header header;
        int position = ((UnkVObj_801671B0*)input)->vf5();
        read__14JSUInputStreamFPvl(input, (u32)&header, sizeof(Header));
        *(u32*)(self + 8) = header.blockType;
        position += header.blockLength;
        fn_80176AE4(self, parent, input);
        fn_80167354(input, position, 0);
    } else {
        Header header;
        int position = ((UnkVObj_801671B0*)input)->vf5();
        fn_80167298(input, &header, sizeof(Header));
        *(u32*)(self + 8) = header.blockType;
        position += header.blockLength;
        fn_801784B0(self, parent, input);
        fn_80167354(input, position, 0);
    }
    return self;
}

extern "C" void fn_80176AE4(void* self, void* parent, UnkVObj_801670D0* input) {
    u8 count;
    u32 tag;
    s16 left, top, width, height;
    u16 angle;
    u8 base, alpha, influence;
    read__14JSUInputStreamFPvl(input, (u32)&count, 1);
    read__14JSUInputStreamFPvl(input, (u32)&((J2DPane*)self)->mIsVisible, 1);
    ((JSUInputStream*)input)->skip(2);
    read__14JSUInputStreamFPvl(input, (u32)&tag, 4);
    ((J2DPane*)self)->mTag = tag;
    read__14JSUInputStreamFPvl(input, (u32)&left, 2);
    f32 x = left;
    read__14JSUInputStreamFPvl(input, (u32)&top, 2);
    f32 y = top;
    read__14JSUInputStreamFPvl(input, (u32)&width, 2);
    f32 right = x + width;
    read__14JSUInputStreamFPvl(input, (u32)&height, 2);
    ((J2DPane*)self)->mBounds.set(x, y, right, y + height);
    count -= 6;
    ((J2DPane*)self)->mAngleX = 0.0f;
    ((J2DPane*)self)->mAngleY = 0.0f;
    ((J2DPane*)self)->mAngleZ = 0.0f;
    if (count) {
        read__14JSUInputStreamFPvl(input, (u32)&angle, 2);
        ((J2DPane*)self)->mAngleZ = angle;
        count--;
    }
    if (count) {
        read__14JSUInputStreamFPvl(input, (u32)&base, 1);
        ((J2DPane*)self)->mBasePosition = base;
        count--;
    } else {
        ((J2DPane*)self)->mBasePosition = 0;
    }
    ((J2DPane*)self)->mRotationAxis = 'z';
    ((J2DPane*)self)->mAlpha = 255;
    if (count) {
        read__14JSUInputStreamFPvl(input, (u32)&alpha, 1);
        ((J2DPane*)self)->mAlpha = alpha;
        count--;
    }
    ((J2DPane*)self)->mIsInfluencedAlpha = true;
    if (count) {
        read__14JSUInputStreamFPvl(input, (u32)&influence, 1);
        ((J2DPane*)self)->mIsInfluencedAlpha = influence != 0;
        count--;
    }
    fn_801671B0((UnkVObj_801671B0*)input, 4);
    if (parent) {
        u8* tree = (u8*)&((J2DPane*)self)->mTree;
        if (tree) tree += 12;
        JSUPtrList_append(&((J2DPane*)parent)->mTree, tree);
    }
    ((J2DPane*)self)->mCullMode = 0;
    ((J2DPane*)self)->mColorAlpha = 255;
    ((J2DPane*)self)->mIsConnected = false;
    ((J2DPane*)self)->mAnimPaneIndex = 0xffff;
    ((J2DPane*)self)->mScale.x = 1.0f;
    ((J2DPane*)self)->mScale.y = 1.0f;
    ((J2DPane*)self)->mMessageID = 0;
    fn_80176E24(self, (int)parent);
    ((J2DPane*)self)->calcMtx();
}

#pragma push
#pragma fp_contract off
extern "C" void fn_80176E24(void* p, int mode) {
    J2DPane* pane = (J2DPane*)p;
    J2DPane* parent = (J2DPane*)mode;
    f32 x = 0.0f, y = 0.0f;
    int col = pane->mBasePosition % 3;
    if (col == 1) x = pane->getWidth() / 2.0f;
    else if (col == 2) x = pane->getWidth();
    int row = pane->mBasePosition / 3;
    if (row == 1) y = pane->getHeight() / 2.0f;
    else if (row == 2) y = pane->getHeight();
    pane->mOffset.x = pane->mBounds.i.x + x;
    pane->mOffset.y = pane->mBounds.i.y + y;
    pane->mAnchorPoint.x = x;
    pane->mAnchorPoint.y = y;
    f32 dx = -pane->mOffset.x;
    f32 dy = -pane->mOffset.y;
    pane->mBounds.i.x += dx;
    pane->mBounds.i.y += dy;
    pane->mBounds.f.x += dx;
    pane->mBounds.f.y += dy;
    if (parent) {
        f32 w = parent->getWidth();
        f32 h = parent->getHeight();
        int base = parent->mBasePosition;
        col = base % 3;
        if (col == 1) pane->mOffset.x -= w / 2.0f;
        else if (col == 2) pane->mOffset.x -= w;
        row = base / 3;
        if (row == 1) pane->mOffset.y -= h / 2.0f;
        else if (row == 2) pane->mOffset.y -= h;
    }
}
#pragma pop

#pragma dont_inline on
extern "C" void* fn_80176FE8(u8* self, s16 param_2) {
    if (self) {
        *(void**)self = (void*)lbl_80298C88;
        u8* p = *(u8**)(self + 0xdc);
        if (p) {
            p -= 0xc;
        }
        while (p) {
            u8* next = *(u8**)(p + 0x18);
            if (next) {
                next -= 0xc;
            }
            VObj_8016C34C* child = *(VObj_8016C34C**)(p + 0xc);
            p = next;
            if (child) {
                child->v0(1);
            }
        }
        if (self + 0xdc) {
            if (self + 0xe8) {
                fn_80166B70(self + 0xe8, 0);
            }
            if (self + 0xdc) {
                fn_80166C08(self + 0xdc, 0);
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" void* fn_80178424(char*);
extern "C" void* fn_8017845C(char*);
extern "C" void fn_80177728(void* pane, f32* rect) {
    J2DPane* child;
    const JGeometry::TBox2f& box = *(JGeometry::TBox2f*)rect;
    JGeometry::TBox2f bounds;
    if (0.0f == ((J2DPane*)pane)->mBounds.i.x) {
        f32 start = box.i.x;
        bounds.i.x = 0.0f;
        bounds.f.x = box.f.x - start;
        ((J2DPane*)pane)->mOffset.x = start;
    } else if (0.0f == ((J2DPane*)pane)->mBounds.f.x) {
        bounds.f.x = 0.0f;
        bounds.i.x = -(box.f.x - box.i.x);
        ((J2DPane*)pane)->mOffset.x = box.f.x;
    } else {
        bounds.f.x = (box.f.x - box.i.x) / 2.0f;
        bounds.i.x = -bounds.f.x;
        ((J2DPane*)pane)->mOffset.x = (box.i.x + box.f.x) / 2.0f;
    }
    if (0.0f == ((J2DPane*)pane)->mBounds.i.y) {
        f32 start = box.i.y;
        bounds.i.y = 0.0f;
        bounds.f.y = box.f.y - start;
        ((J2DPane*)pane)->mOffset.y = start;
    } else if (0.0f == ((J2DPane*)pane)->mBounds.f.y) {
        bounds.f.y = 0.0f;
        bounds.i.y = -(box.f.y - box.i.y);
        ((J2DPane*)pane)->mOffset.y = box.f.y;
    } else {
        bounds.f.y = (box.f.y - box.i.y) / 2.0f;
        bounds.i.y = -bounds.f.y;
        ((J2DPane*)pane)->mOffset.y = (box.i.y + box.f.y) / 2.0f;
    }
    f32 dx = bounds.i.x - ((J2DPane*)pane)->mBounds.i.x;
    f32 dy = bounds.i.y - ((J2DPane*)pane)->mBounds.i.y;
    child = (J2DPane*)fn_80178424((char*)((J2DPane*)pane));
    while (child) {
        child->mOffset.x += dx;
        child->mOffset.y += dy;
        if (0.0f != dx || 0.0f != dy) child->calcMtx();
        child = (J2DPane*)fn_8017845C((char*)child);
    }
    ((J2DPane*)pane)->mBounds = bounds;
    J2DPane* parent = (J2DPane*)fn_80178494(((J2DPane*)pane));
    if (parent) {
        ((J2DPane*)pane)->mOffset.x += parent->mBounds.i.x;
        ((J2DPane*)pane)->mOffset.y += parent->mBounds.i.y;
    }
    ((J2DPane*)pane)->calcMtx();
}

#pragma dont_inline reset
extern "C" void fn_80177970(void* self, f32 a, f32 b) {
    f32 w = *(f32*)((char*)self + 0x28) - *(f32*)((char*)self + 0x20);
    f32 h = *(f32*)((char*)self + 0x2c) - *(f32*)((char*)self + 0x24);
    f32 rect[4];
    rect[0] = a;
    rect[1] = b;
    rect[2] = a + w;
    rect[3] = b + h;
    fn_80177728(self, rect);
}

extern "C" void fn_801779C4(void* self, f32 a, f32 b) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
        virtual void vf2c();
    };
    *(f32*)((char*)self + 0xd4) += a;
    *(f32*)((char*)self + 0xd8) += b;
    ((Obj*)self)->vf2c();
}

extern "C" void fn_80177A08(J2DPane* self, f32 x, f32 y) {
    JGeometry::TBox2<f32> box = self->mBounds;

    f32 offsetX = self->mOffset.x;
    f32 offsetY = self->mOffset.y;
    box.addPos(offsetX, offsetY);

    const J2DPane* parent = (const J2DPane*)fn_80178494(self);
    if (parent) {
        f32 parentX = -parent->mBounds.i.x;
        f32 parentY = -parent->mBounds.i.y;
        box.addPos(parentX, parentY);
    }

    box.f.x = box.i.x + x;
    box.f.y = box.i.y + y;
    fn_80177728(self, (f32*)&box);
}

extern "C" f32 lbl_802EE358[];
extern "C" void* fn_80178494(void* self);
extern "C" void* fn_80177B10(void* self) {
    u32 v;
    f32* lbl = lbl_802EE358;
    v = *(u32*)((u8*)self + 0x28);
    *(u32*)&lbl[0] = *(u32*)((u8*)self + 0x20);
    *(u32*)&lbl[1] = *(u32*)((u8*)self + 0x24);
    *(u32*)&lbl[2] = v;
    *(u32*)&lbl[3] = *(u32*)((u8*)self + 0x2c);
    lbl[0] = lbl[0] + *(f32*)((u8*)self + 0xd4);
    lbl[1] = lbl[1] + *(f32*)((u8*)self + 0xd8);
    lbl[2] = lbl[2] + *(f32*)((u8*)self + 0xd4);
    lbl[3] = lbl[3] + *(f32*)((u8*)self + 0xd8);
    if (fn_80178494(self) != nullptr) {
    }
    return lbl;
}

extern "C" void fn_80177BF0(void* self, s8 flag, f32 a, f32 b, f32 c) {
    *(f32*)((char*)self + 0xc4) = a;
    *(f32*)((char*)self + 0xc8) = b;
    *(s8*)((char*)self + 0xb6) = flag;
    fn_80177C20(self, c);
}

extern "C" void fn_80177C20(void* param_1, f32 v) {
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void vf2c();
        u8 pad[0xb2];
        s8 axis;
        u8 pad2;
        f32 x;
        f32 y;
        f32 z;
    };
    Obj* o = (Obj*)param_1;
    if (o->axis == 'x') {
        o->x = v;
    } else if (o->axis == 'y') {
        o->y = v;
    } else {
        o->z = v;
    }
    o->vf2c();
}

extern "C" f32 fn_80177C78(void* self) {
    s8 axis = *(s8*)((char*)self + 0xb6);
    if (axis == 'x') {
        return *(f32*)((char*)self + 0xb8);
    } else if (axis == 'y') {
        return *(f32*)((char*)self + 0xbc);
    }
    return *(f32*)((char*)self + 0xc0);
}

extern "C" void fn_80177CA8(void* self, f32* r) {
    f32* p = (f32*)self;
    f32 t[4];
    t[0] = r[0];
    t[1] = r[1];
    t[2] = r[2];
    t[3] = r[3];
    t[0] += p[12];
    t[2] += p[12];
    t[1] += p[13];
    t[3] += p[13];
    if (p[16] <= t[0]) p[16] = t[0];
    if (p[17] <= t[1]) p[17] = t[1];
    if (p[18] >= t[2]) p[18] = t[2];
    if (p[19] >= t[3]) p[19] = t[3];
}

extern "C" void* fn_80177D24(char* self, u64 id)
{
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12();
        virtual void* vf3c(u64 id);
    };
    char* n;
    void* r;
    if (id == *(u64*)(self + 0x10)) {
        return self;
    }
    n = *(char**)(self + 0xdc);
    if (n != 0) {
        n -= 0xc;
    }
    while (n != 0) {
        r = (*(Obj**)(n + 0xc))->vf3c(id);
        if (r != 0) {
            return r;
        }
        n = *(char**)(n + 0x18);
        if (n != 0) {
            n -= 0xc;
        }
    }
    return 0;
}

extern "C" void* fn_80177DD4(char* self, u64 id)
{
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
        virtual void* vf40(u64 id);
    };
    char* n;
    void* r;
    if (id == *(u64*)(self + 0x18)) {
        return self;
    }
    n = *(char**)(self + 0xdc);
    if (n != 0) {
        n -= 0xc;
    }
    while (n != 0) {
        r = (*(Obj**)(n + 0xc))->vf40(id);
        if (r != 0) {
            return r;
        }
        n = *(char**)(n + 0x18);
        if (n != 0) {
            n -= 0xc;
        }
    }
    return 0;
}

extern "C" u8 fn_80177E84(char* self, void* arg)
{
    struct Obj {
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
        virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
        virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
        virtual void v15(); virtual void v16();
        virtual u8 vf4c(void* arg);
    };
    char* n = *(char**)(self + 0xdc);
    if (n != 0) {
        n -= 0xc;
    }
    while (n != 0) {
        if ((*(Obj**)(n + 0xc))->vf4c(arg)) {
            return 1;
        }
        n = *(char**)(n + 0x18);
        if (n != 0) {
            n -= 0xc;
        }
    }
    return 0;
}

extern "C" u8 fn_80177F0C(char* self, void* arg)
{
    char* n = *(char**)(self + 0xdc);
    if (n != 0) {
        n -= 0xc;
    }
    while (n != 0) {
        if ((*(UnkVObj_80166424**)(n + 0xc))->vf18(arg)) {
            return 1;
        }
        n = *(char**)(n + 0x18);
        if (n != 0) {
            n -= 0xc;
        }
    }
    return 0;
}

extern "C" void fn_801C61AC(Mtx, f32, f32, f32);
extern "C" void fn_801C5F6C(Mtx, char, f32);
extern "C" void fn_801C5DA8(Mtx, Mtx, Mtx);
extern "C" void fn_801C6254(Mtx, Mtx, f32, f32, f32);
extern "C" void fn_801C61E0(Mtx, Mtx, f32, f32, f32);
extern "C" void fn_80177F94(u8* self, f32 x, f32 y, f32 ox, f32 oy) {
    Mtx rx, ry, rz, rot, trans, tmp;
    f32 dx = *(f32*)(self + 0xc4) - ox;
    f32 dy = *(f32*)(self + 0xc8) - oy;
    fn_801C61AC(trans, -dx, -dy, 0.0f);
    fn_801C5F6C(rx, 'x', 0.017453292f * *(f32*)(self + 0xb8));
    fn_801C5F6C(ry, 'y', 0.017453292f * *(f32*)(self + 0xbc));
    fn_801C5F6C(rz, 'z', 0.017453292f * -*(f32*)(self + 0xc0));
    fn_801C5DA8(rz, rx, tmp);
    fn_801C5DA8(ry, tmp, rot);
    fn_801C6254(trans, *(Mtx*)(self + 0x50), *(f32*)(self + 0xcc), *(f32*)(self + 0xd0), 1.0f);
    fn_801C5DA8(rot, *(Mtx*)(self + 0x50), tmp);
    fn_801C61E0(tmp, *(Mtx*)(self + 0x50), x + dx, y + dy, 0.0f);
}

extern "C" void fn_801780D4(char* self, u8 v)
{
    char* n;
    *(u8*)(self + 0xb1) = v;
    n = *(char**)(self + 0xdc);
    if (n != 0) {
        n -= 0xc;
    }
    while (n != 0) {
        (*(UnkVObj_80166424**)(n + 0xc))->vf6(v);
        n = *(char**)(n + 0x18);
        if (n != 0) {
            n -= 0xc;
        }
    }
}

extern f32 lbl_80301B38;
extern "C" void fn_8017814C(void* p, s32 arg1) {
    VObj_8017814C* self = (VObj_8017814C*)p;
    s32 temp_r0;
    u32 temp_r0_2;
    *(u8*)((u8*)self + 0xb7) = arg1;
    *(u8*)((u8*)self + 0xb6) = 0x7A;
    *(f32*)((u8*)self + 0xc4) = lbl_80301B20;
    temp_r0 = arg1 % 3;
    if (temp_r0 == 1) {
        *(f32*)((u8*)self + 0xc4) = (*(f32*)((u8*)self + 0x28) - *(f32*)((u8*)self + 0x20)) * lbl_80301B38;
    } else if (temp_r0 == 2) {
        *(f32*)((u8*)self + 0xc4) = *(f32*)((u8*)self + 0x28) - *(f32*)((u8*)self + 0x20);
    }
    *(f32*)((u8*)self + 0xc8) = lbl_80301B20;
    temp_r0_2 = arg1 / 3;
    if ((s32)temp_r0_2 == 1) {
        *(f32*)((u8*)self + 0xc8) = (*(f32*)((u8*)self + 0x2c) - *(f32*)((u8*)self + 0x24)) * lbl_80301B38;
    } else if ((s32)temp_r0_2 == 2) {
        *(f32*)((u8*)self + 0xc8) = *(f32*)((u8*)self + 0x2c) - *(f32*)((u8*)self + 0x24);
    }
    self->v9();
}

extern "C" void fn_8017823C(J2DPane* self, bool enable, bool adjust)
{
    if (adjust && self->mIsInfluencedAlpha != enable) {
        J2DPane* parent = (J2DPane*)fn_80178494(self);
        u8 alpha = 255;
        while (parent) {
            u8 a = parent->getAlpha();
            if (!a) {
                alpha = 0;
                break;
            }
            alpha = (u8)((f32)alpha * (f32)a / 255.0f);
            if (!parent->mIsInfluencedAlpha)
                break;
            parent = (J2DPane*)fn_80178494(parent);
        }
        if (enable) {
            if (!alpha) {
                self->setAlpha(0);
            } else {
                f32 value = 255.0f * ((f32)self->getAlpha() / alpha);
                u8 result = value > 255.0f ? (u8)255 : (u8)value;
                self->setAlpha(result);
            }
        } else {
            self->setAlpha((u8)(alpha * self->getAlpha() / 255.0f));
        }
    }
    self->mIsInfluencedAlpha = enable;
}

extern "C" void* fn_80178424(char* self)
{
    char* l = *(char**)(self + 0xdc);
    char* n = l;
    if (l != 0) {
        n = l - 0xc;
    }
    if (n == 0) {
        return 0;
    }
    if (l != 0) {
        l -= 0xc;
    }
    return *(void**)(l + 0xc);
}

extern "C" void fn_801784B0(void* self, void* parent, UnkVObj_801670D0* input)
{
    struct TreeHelper {
        static inline void appendChild(void* list, JSUTree<J2DPane>* child) {
            JSUPtrList_append(list, (JSUPtrLink*)child);
        }
    };
    ((JSURandomInputStream*)input)->getPosition();

    J2DPaneExBlock data;
    read__14JSUInputStreamFPvl(input, (u32)&data, sizeof(data));
    ((J2DPane*)self)->mAnimPaneIndex = data.mAnimIndex;
    ((J2DPane*)self)->mIsVisible     = (u8)data.mIsVisible;
    ((J2DPane*)self)->mTag           = data.mTag;
    ((J2DPane*)self)->mMessageID     = data.mMessageID;

    ((J2DPane*)self)->mScale.x = data.mWidthScale;
    ((J2DPane*)self)->mScale.y = data.mHeightScale;

    ((J2DPane*)self)->mAngleX = data.mAngleX;
    ((J2DPane*)self)->mAngleY = data.mAngleY;
    ((J2DPane*)self)->mAngleZ = data.mAngleZ;

    ((J2DPane*)self)->mOffset.x     = data.mOffsetX;
    ((J2DPane*)self)->mOffset.y     = data.mOffsetY;
    ((J2DPane*)self)->mRotationAxis = J2DROTATE_Z;

    if (data.mBasePosition % 3 == 0) {
        ((J2DPane*)self)->mAnchorPoint.x = 0.0f;
    } else if (data.mBasePosition % 3 == 1) {
        ((J2DPane*)self)->mAnchorPoint.x = data.mWidth / 2;
    } else {
        ((J2DPane*)self)->mAnchorPoint.x = data.mWidth;
    }

    if (data.mBasePosition / 3 == 0) {
        ((J2DPane*)self)->mAnchorPoint.y = 0.0f;
    } else if (data.mBasePosition / 3 == 1) {
        ((J2DPane*)self)->mAnchorPoint.y = data.mHeight / 2;
    } else {
        ((J2DPane*)self)->mAnchorPoint.y = data.mHeight;
    }

    ((J2DPane*)self)->mBounds.set(-((J2DPane*)self)->mAnchorPoint.x, -((J2DPane*)self)->mAnchorPoint.y, data.mWidth - ((J2DPane*)self)->mAnchorPoint.x, data.mHeight - ((J2DPane*)self)->mAnchorPoint.y);
    ((J2DPane*)self)->mBasePosition = data.mBasePosition;

    ((J2DPane*)self)->mAlpha             = 255;
    ((J2DPane*)self)->mIsInfluencedAlpha = false;

    if (parent) {
        TreeHelper::appendChild(&((J2DPane*)parent)->mTree, &((J2DPane*)self)->mTree);
    }

    ((J2DPane*)self)->mCullMode    = GX_CULL_NONE;
    ((J2DPane*)self)->mColorAlpha  = 255;
    ((J2DPane*)self)->mIsConnected = false;
    ((J2DPane*)self)->calcMtx();
}

extern "C" void* fn_801189FC(JUTResReference* self, JSURandomInputStream* stream, u32 resType, JKRArchive* archive);
extern "C" J2DDataManage* lbl_802FF6A0;
extern "C" void* fn_80178774(J2DPane* self, JSURandomInputStream* stream, u32 resType, JKRArchive* archive)
{
    JUTResReference resRef;

    void* pointer;
    if (archive == nullptr) {
        if (lbl_802FF6A0 == nullptr) {
            pointer = fn_801189FC(&resRef, stream, resType, nullptr);
        } else {
            s32 prevPos = stream->getPosition();
            pointer = fn_801189FC(&resRef, stream, resType, nullptr);
            if (pointer == nullptr) {
                fn_80167354((UnkVObj_801670D0*)stream, prevPos, 0);
                pointer = lbl_802FF6A0->get(stream);
            }
        }
    } else {
        s32 prevPos = stream->getPosition();
        pointer = fn_801189FC(&resRef, stream, resType, archive);
        if (pointer == nullptr) {
            fn_80167354((UnkVObj_801670D0*)stream, prevPos, 0);
            pointer = fn_801189FC(&resRef, stream, resType, nullptr);
        }

        if (pointer == nullptr) {
            if (lbl_802FF6A0 != nullptr) {
                fn_80167354((UnkVObj_801670D0*)stream, prevPos, 0);
                pointer = lbl_802FF6A0->get(stream);
            }
        }
    }
    return pointer;
}

extern "C" void fn_801788C0(VObj_801788C0* self, Msg_801788C0* p)
{
    if (p != nullptr) {
        switch (p->kind) {
        case 0:
            self->v22();
            break;
        case 1:
            self->v23();
            break;
        case 7:
            self->v28();
            break;
        case 4:
            self->v25();
            break;
        case 2:
            self->v24();
            break;
        case 6:
            self->v27();
            break;
        case 5:
            self->v26();
            break;
        case 3:
        default:
            break;
        }
    }
}

extern "C" void fn_80178990(u8* p, u32 v) { *(u32*)(p + 0xf8) = v; }

extern "C" void fn_80178C9C(Pane_80178C9C* self, const AnmTransform_80178C9C* transform) {
    if (self->mAnimPaneIndex != 0xFFFF && transform != nullptr) {
        TransformInfo_80178C9C info;
        transform->getTransform(self->mAnimPaneIndex, &info);
        self->mScaleX = info.sx;
        self->mScaleY = info.sz;
        self->mAngleX = 360.0f * (f32)(u16)info.rx / 65535.0f;
        self->mAngleY = 360.0f * (f32)(u16)info.rz / 65535.0f;
        self->mAngleZ = 360.0f * (f32)(u16)info.ry / 65535.0f;
        self->mOffsetX = info.tx;
        self->mOffsetY = info.tz;
        self->calcMtx();
    }
}

extern "C" void fn_80178DA4(void* param_1)
{
}

extern "C" void fn_80178DA8(void)
{
}

extern "C" void fn_80178DAC(void)
{
}

extern "C" void fn_80178DB0(void* param_1) {
    register void* vtable = *(void**)param_1;
    void (*func)(void) = *(void(**)(void))((u8*)vtable + 0x74);
    func();
}

extern "C" u32 fn_80178E08(void) { return 0x10; }

extern "C" void fn_80178E10(VObj_80178E10* self, u8 flag) {
    int mode = 0;
    if (flag) {
        mode = 2;
    }
    self->vf20(mode);
}

extern "C" int fn_80178E4C(int param_1) {
    *(u8*)(param_1 + 0xb5) = 0;
    return 0;
}

extern "C" void fn_80178E5C(void* param_1)
{
}

extern "C" void fn_80178E60(void) {
}

