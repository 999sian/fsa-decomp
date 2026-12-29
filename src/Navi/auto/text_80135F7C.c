#include "types.h"

extern void* lbl_80292EC4[];
struct Block_80139AA8 {
    u32 size;
    u16 type;
    u16 length;
};

struct Base_80139AA8 {
    void* data;
    u32 length;
    void** vtable;
    u32 unkC;
    u32 unk10;
    void* body;

};

extern void* lbl_80292EB4[];
extern "C" void fn_80136418(void*);

extern void* lbl_80292E70[];
extern "C" void fn_80136A40(void*);

extern void* lbl_80292E2C[];
extern "C" void fn_80136AA0(void*);

extern void* lbl_80292DE4[];
extern "C" void fn_80136EA0(void*);

extern void* lbl_80292DA4[];
extern "C" void fn_801377A0(void*);

extern void* lbl_80292D58[];
extern "C" void fn_801382A8(void*);


struct Div_80136594 {
    int quot;
    int rem;
};

struct Base_8013AA24 {
    u32 unk[2];
};
struct Attributes_8013949C {
    void** list;
    u8* range;
    u32* value;
};

struct Function_8013949C {
    virtual void v0();
    virtual void v3();
    virtual Attributes_8013949C getAttributes();
    virtual void v5();
    virtual void prepare();
};

struct Block_8013949C : Base_8013AA24 {
    virtual void v0();
    virtual void parse(u32*, void*);
    u32 unkC[2];
    Function_8013949C* function;
};

// The object that runs the others.
struct Control_8013AA24 {
    /* 0x00 */ u8 unk_0x00[0x54];
    /* 0x54 */ s32 suspend;
};

// An object that is moved forward through its commands.
struct Obj_8013AA24 : Base_8013AA24 {
    virtual void v0();
    virtual void begin();
    virtual void end();
    virtual void v3(u32, u8*, u32);
    virtual void wait(u32 frames);
    virtual void data(const void*, u32, const void*, u32);

    /* 0x0C */ u8 unk_0x0C[8];
    /* 0x14 */ Control_8013AA24* control;
    /* 0x18 */ u8 unk_0x18[4];
    /* 0x1C */ u16 flags; // 0x8000: stopped
    /* 0x1E */ bool started;
    /* 0x20 */ s32 suspend;
    /* 0x24 */ u8* command;
    /* 0x28 */ u8* nextCommand;
    /* 0x2C */ u32 waitFrames;
    /* 0x30 */ s32 state;
};

struct VObj_801367EC {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual f64 v5(f64 x);
};
struct Vec_801367EC {
    u32 unk_0x0;
    VObj_801367EC** begin;
    VObj_801367EC** end;
};
struct Range_801367EC {
    VObj_801367EC** cur;
    VObj_801367EC** end;
    VObj_801367EC* next() { return *cur++; }
    bool done() const { return !(cur != end); }
};

struct VObj_8013B620 {
    virtual void v0();
    virtual void v1(void* a);
    virtual void v2();
    virtual void v3(void* a);
};

struct VObj_8013B7B8 {
    virtual void v0();
    virtual void v1(void* a);
};

struct Block_8013B178 {
    u32 unk_0x0;
    u32 type;
    u16 unk_0x8;
    u16 idSize;
    u8 id[1];

    const void* getContent() const {
        u32 offset = ((idSize + 3) & ~3) + 0xc;
        return (const u8*)this + offset;
    }
};
inline u32 alignUp_8013B178(u32 size, u32 align) { return (size + align - 1) & ~(align - 1); }
struct ParseBlock_8013B178 {
    const Block_8013B178* raw;

    const Block_8013B178* get() const { return raw; }
    u32 getType() const { return get()->type; }
    u16 getIdSize() const { return get()->idSize; }
    const void* getId() const { return get()->id; }
    u32 getHeaderSize() const { return alignUp_8013B178(getIdSize(), 4) + 0xc; }
    const void* getContent() const {
        return (const void*)((s32)raw + (s32)getHeaderSize());
    }
};
extern "C" void fn_80167A18(void* a, void* b, void* c, void* d);
struct NodeIter_8013B178 {
    void* node;
    NodeIter_8013B178(void* n) { node = n; }
};
struct Iter_8013B178 {
    NodeIter_8013B178 it;
    Iter_8013B178(NodeIter_8013B178 i) : it(i) {}
};
struct List_8013B178 {
    u32 size;
    void* next;
    void* prev;

    NodeIter_8013B178 nodeEnd() { return NodeIter_8013B178(&next); }
    Iter_8013B178 end() { return Iter_8013B178(nodeEnd()); }

    void pushBack(void* node) {
        void* it[6];
        void* const end = &next;
        it[1] = end;
        it[0] = end;
        it[5] = end;
        it[4] = end;
        it[3] = end;
        fn_80167A18(&it[2], this, &it[3], node);
    }
};
extern "C" inline NodeIter_8013B178 listInsert_8013B178(List_8013B178* list, Iter_8013B178 it, void* node) {
    NodeIter_8013B178 fn_80167A18(void*, NodeIter_8013B178, void*);
    return fn_80167A18(list, it.it, node);
}
extern "C" inline void listInsert_80139F08(List_8013B178* list, Iter_8013B178 it, void* node) {
    NodeIter_8013B178 fn_80167A18(void*, NodeIter_8013B178, void*);
    fn_80167A18(list, it.it, node);
}
extern "C" inline void listPushBack_80139F08(List_8013B178* list, void* node) {
    listInsert_80139F08(list, list->end(), node);
}
struct List_80139F08 {
    u32 size;
    void* next;
    void* prev;
    NodeIter_8013B178 nodeEnd() { return NodeIter_8013B178(&next); }
    Iter_8013B178 end() { return Iter_8013B178(nodeEnd()); }
    void pushBack2(void* node) {
        listInsert_80139F08((List_8013B178*)this, end(), node);
    }
};
struct Object_8013B178 {
    u8 unk_0x0[0x14];
    void* control;
    u8 unk_0x18[6];
    u8 m_0x1e;
    u8 unk_0x1f[9];
    const void* m_0x28;
    u32 m_0x2c;
    u32 m_0x30;

    void setSequence(const void* content) {
        m_0x1e = 0;
        m_0x30 = 0;
        m_0x28 = content;
        m_0x2c = 0;
    }
};
struct Factory_8013B178 {
    virtual void v0();
    virtual Object_8013B178* create(const Block_8013B178** block);
};

struct Iter_8013A388 {
    void* node;
};
inline bool iterEq_8013A388(Iter_8013A388 x, Iter_8013A388 y) { return x.node == y.node; }
inline bool iterNe_8013A388(Iter_8013A388 x, Iter_8013A388 y) { return !iterEq_8013A388(x, y); }
inline bool iterNe2_8013A388(Iter_8013A388 x, Iter_8013A388 y) {
    Iter_8013A388 tx = x;
    Iter_8013A388 ty = y;
    return iterNe_8013A388(tx, ty);
}
struct ListIter_8013AE14 {
    void* node;
    ListIter_8013AE14() {}
    ListIter_8013AE14(void* n) : node(n) {}
    ListIter_8013AE14(const ListIter_8013AE14& o) : node(o.node) {}
};
inline bool operator==(ListIter_8013AE14 a, ListIter_8013AE14 b) { return a.node == b.node; }
inline bool operator!=(ListIter_8013AE14 a, ListIter_8013AE14 b) { return !(a == b); }
inline Iter_8013A388 iterCopy_8013A388(Iter_8013A388 x) { Iter_8013A388 t = x; return t; }
inline bool iterNe3_8013A388(Iter_8013A388 x, Iter_8013A388 y) { return iterNe_8013A388(x, y); }


struct Obj_8013A024 {
    u8 unk_0x0[0x8];
    void* m_0x8;
    u8 unk_0xc[0xc];
    void* m_0x18;
};
extern "C" f32 fn_80137F4C(void* param_1);
extern "C" f64 fn_80137F58(void* p, f32 x);
extern "C" f64 fn_80137F88(void* p, f32 x);


extern "C" f32 fn_801375FC(void* param_1, u32* param_2);
extern "C" f64 fn_80137610(void* param_1, f64* param_2);
extern "C" f64 fn_80137644(void* param_1, f64* param_2);
extern "C" void fn_801376D0(void* param_1, void* param_2);
extern "C" u32 fn_8013BD28(void* param_1, u32* param_2);

struct System_8013B48C {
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
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual int findObject(void**, const void*, int);
};

struct VObj_8013BC94 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7(u32, void*, void*);
};

struct PmfObj_80136148;
typedef void (PmfObj_80136148::*PmfFunc_80136148)(s32, void*, s32);
struct PmfObj_80136148 {
    void m_call(s32, void*, s32);
};

struct KeyIter {
    f32* p;
};

extern char lbl_802911A0[];
extern char lbl_80292C80[];

struct StrideIter {
    f32* p;
    u32 stride;

    StrideIter(const StrideIter& o) : p(o.p), stride(o.stride) {}
    StrideIter& operator++() { p += stride; return *this; }
    StrideIter& operator+=(s32 n) { p += stride * n; return *this; }
};

static inline s32 StrideIter_distance(StrideIter first, StrideIter last) {
    StrideIter* f = &first;
    StrideIter* l = &last;
    return (l->p - f->p) / l->stride;
}

static inline s32 KeyIter_distance(KeyIter first, KeyIter last) {
    return (s32*)last.p - (s32*)first.p;
}

struct NaviTracker {
    virtual void fn_0();
    virtual void fn_1();
    virtual void fn_2();
    virtual void fn_3(s32);
    virtual u32 fn_4();
    virtual void fn_5(u32);
    virtual u32 fn_6();
    virtual void fn_7(u32);
    virtual void fn_8();
    virtual void fn_9();
    virtual void fn_10();
    virtual void fn_11();
    virtual void fn_12();
    virtual s32 fn_13(u32*, u32, s32);
    virtual void fn_14();
    virtual s32 fn_15(u32*, u32, s32);
};

// JStudio::TFunctionValue_list_parameter's iterator: elements are pairs of floats, the first is the key.
struct IteratorBase {}; // std::iterator
struct PairIter : public IteratorBase {
    f32* p;

    explicit PairIter(f32* value) : p(value) {}
    f32& operator*() const { return *p; }
    PairIter& operator++() { p += 2; return *this; }
    PairIter& operator--() { p -= 2; return *this; }
    PairIter& operator+=(s32 n) { p += n * 2; return *this; }
    PairIter& operator-=(s32 n) { p -= n * 2; return *this; }
};

static inline bool operator==(const PairIter& a, const PairIter& b) { return a.p == b.p; }

struct HermiteIter : public IteratorBase {
    f32* p;
    u32 stride;

    HermiteIter(f32* value, u32 s) : p(value), stride(s) {}
    f32& operator*() const { return *p; }
    HermiteIter& operator++() { p += stride; return *this; }
    HermiteIter& operator--() { p -= stride; return *this; }
    HermiteIter& operator+=(s32 n) { p += stride * n; return *this; }
    HermiteIter& operator-=(s32 n) { p -= stride * n; return *this; }
};

static inline bool operator==(const HermiteIter& a, const HermiteIter& b) { return a.p == b.p; }

static inline s32 HermiteIter_distance(HermiteIter first, HermiteIter last) {
    return (u32)(last.p - first.p) / last.stride;
}

static inline s32 PairIter_distance(PairIter first, PairIter last) {
    return (u32)(last.p - first.p) / 2;
}

struct LessF64 {
    bool operator()(const f64& a, const f64& b) const { return a < b; }
};

extern "C" PairIter fn_80139364(PairIter first, PairIter last, const f64& val, LessF64 less); // std::upper_bound
extern "C" HermiteIter fn_801393E4(HermiteIter first, HermiteIter last, const f64& val, LessF64 less); // std::upper_bound

static inline s32 getDistance(const PairIter& first, const PairIter& last) {
    return PairIter_distance(first, last);
}

static inline s32 getDistance(const HermiteIter& first, const HermiteIter& last) {
    return HermiteIter_distance(first, last);
}

static inline PairIter findUpperBound_all(const PairIter& first, const PairIter& last, const f64& val, const LessF64& less) {
    return fn_80139364(first, last, val, less);
}

static inline HermiteIter findUpperBound_all(const HermiteIter& first, const HermiteIter& last, const f64& val, const LessF64& less) {
    return fn_801393E4(first, last, val, less);
}

// These start next to the value's probable place and take steps that grow 8 times each.
template <typename Iterator, typename T, typename Predicate>
inline Iterator findUpperBound_begin(Iterator first, Iterator last, const T& val, Predicate less) {
    if (first == last) {
        return last;
    }
    s32 dist = getDistance(first, last);
    s32 step = 1;
    Iterator it(first);
    while (true) {
        if (less(val, *it)) {
            if (step == 1) {
                return it;
            }
            break;
        }
        dist -= step;
        first = it;
        if (dist <= 0) {
            it = last;
            break;
        }
        it += step;
        step *= 8;
    }
    return findUpperBound_all(first, it, val, less);
}

template <typename Iterator, typename T, typename Predicate>
inline Iterator findUpperBound_end(Iterator first, Iterator last, const T& val, Predicate less) {
    if (first == last) {
        return last;
    }
    --last;
    s32 dist = getDistance(first, last);
    s32 step = 1;
    Iterator it(last);
    while (true) {
        if (!less(val, *it)) {
            if (step == 1) {
                return ++it;
            }
            break;
        }
        dist -= step;
        last = it;
        if (dist <= 0) {
            it = first;
            break;
        }
        it -= step;
        step *= 8;
    }
    ++last;
    return findUpperBound_all(it, last, val, less);
}

typedef PairIter It_80138B20;
typedef LessF64 Tag_80138B20;
typedef HermiteIter It2_80138DA8;
extern "C" HermiteIter fn_80138E2C(HermiteIter, HermiteIter, HermiteIter, void*, Tag_80138B20);
extern "C" It_80138B20 fn_80138B7C(It_80138B20, It_80138B20, It_80138B20, void*, Tag_80138B20);

struct VObj_801398CC {
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
    virtual void v3();
    virtual void v4(void*);
};

struct VObj_8013B6EC {
    virtual void v0();
    virtual void v1(void*);
    virtual void v2();
    virtual void v3(void*);
};

struct VObj_8013BA1C {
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
    virtual void v10();
    virtual void v11();
    virtual u8 v12(u32, void*);
};

extern "C" void fn_80133000(void* a, void* b, void* c, void* d);
extern "C" void fn_801C5DA8(void*, void*, void*);

struct VObj_8013C4B0 {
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
    virtual void v10(BOOL, u32, u32);
};

struct VObj_8013C374 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9(u32, u32);
};

struct Parser_8013B018 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual BOOL parse(u8** p, u32 a);
};

struct Ptr_8013B368 { u32* p; };

struct Chunk_8013B368 {
    u8 type;
    u32 size;
    u8* data;
    u8* end;
};

struct VObj_8013B140 {
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(u32**, void*);
    virtual void v6(u32*);
};

extern void* lbl_8029320C[];
extern "C" void* fn_80133C0C(void* ptr, s16 param_2);

extern f32 lbl_802FEAB0[];
extern void* lbl_80292BB4[];
extern void* lbl_80292974[];
extern char lbl_802911A0[];
extern char lbl_80292C80[];
extern void* lbl_80292A08[];
extern "C" void fn_8013BC94(void* a, void* b, void* c, void* d, void* e);
extern "C" void fn_8013C544(void* a, void* b);
extern void fn_80167CD8(void*, u32, u32);
extern void* lbl_802985C8[];
extern void* lbl_80298B14[];
extern void* lbl_80292EC4[];
extern void* lbl_80292EB4[];
extern "C" void fn_80167BB0(void* p, u32 x);
extern void* lbl_80292B94[];
extern "C" void fn_8015AB1C(void*);
static inline void dtor_80167BB0(void* m) {
    if (m != nullptr) {
        fn_80167BB0(m, 0);
    }
}
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80135f7c-0x8013c97c (185 functions). split_file divides it into the game's real files.

extern void* lbl_80292BB4[];
extern "C" void fn_8015AB1C(void* ptr);

struct fn_80139DB0_Obj {
    u8 pad[8];
    virtual void fn_0(s32);
};
extern void* lbl_8029270C[];
extern void* lbl_80292694[];
extern "C" void* fn_80135F7C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8029270C;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292694;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292788[];
extern "C" void* fn_80135FD8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292788;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292694;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292800[];
extern "C" void* fn_80136034(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292800;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292694;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292878[];
extern "C" void* fn_80136090(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292878;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292694;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_802928F0[];
extern "C" void* fn_801360EC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_802928F0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292694;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" f32 fn_801E10DC(void* p, ...);
extern "C" f64 fn_801E9FA0(f64 a, f64 b);
extern "C" u32 lbl_80201F60[];
extern f32 lbl_80301828;
extern f32 lbl_80301898;
struct PmfObj_8013C838;
typedef f32 (PmfObj_8013C838::*PmfFunc_8013C838)(void*, f32);
typedef void (PmfObj_8013C838::*PmfFunc2_8013C838)(f32);
struct PmfObj_8013C838 {
    f32 m_call(void*, f32);
    void m_call2(f32);
};
extern "C" void fn_80136148(void* self, void* p, f32 x) {
    int v = 0;
    if (x >= 0.5f) {
        v = 1;
    }
    PmfFunc_80136148* pmf = (PmfFunc_80136148*)((u8*)self + 4);
    (((PmfObj_80136148*)p)->*(*pmf))(2, &v, 4);
}

extern "C" void fn_801361A4(void* self, void* p, f32 x) {
    int v = 0;
    if (x >= 0.5f) {
        v = 1;
    }
    PmfFunc_80136148* pmf = (PmfFunc_80136148*)((u8*)self + 4);
    (((PmfObj_80136148*)p)->*(*pmf))(2, &v, 4);
}

extern "C" void fn_80136200(void* self, void* p, f32 x) {
    int v = 0;
    if (x >= 0.5f) {
        v = 1;
    }
    PmfFunc_80136148* pmf = (PmfFunc_80136148*)((u8*)self + 4);
    (((PmfObj_80136148*)p)->*(*pmf))(2, &v, 4);
}

extern "C" void fn_8013625C(void* self, void* p, f32 x) {
    int v = 0;
    if (x >= 0.5f) {
        v = 1;
    }
    PmfFunc_80136148* pmf = (PmfFunc_80136148*)((u8*)self + 4);
    (((PmfObj_80136148*)p)->*(*pmf))(2, &v, 4);
}

extern "C" void fn_801362B8(void* self, void* p, f32 x) {
    int v = 0;
    if (x >= 0.5f) {
        v = 1;
    }
    PmfFunc_80136148* pmf = (PmfFunc_80136148*)((u8*)self + 4);
    (((PmfObj_80136148*)p)->*(*pmf))(2, &v, 4);
}

extern "C" u32 fn_80136314(u32 i) {
    u32 tmp = 0;
    u32* p = &lbl_80201F60[i];
    if (i >= 4) {
        p = &tmp;
    }
    if (*p == 0) {
        return lbl_80201F60[0];
    }
    return *p;
}

extern "C" void* fn_8013635C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292BB4;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" f64 fn_801363A4(f64 a, f64 b) {
    f64 m = 2.0 * b;
    f64 r = fn_801E9FA0(a, m);
    if (r < 0.0) {
        r += m;
    }
    if (r >= b) {
        r = m - r;
    }
    return r;
}

extern "C" void fn_80136404(f64* p, f64 a, f64 b) {
    p[0] = a;
    p[1] = b;
    p[2] = b - a;
}

#pragma dont_inline on
extern "C" void fn_80136418(void* param_1) {
    *(void**)param_1 = lbl_802985C8;
    *(void**)((u8*)param_1 + 4) = lbl_80298B14;
    *(u32*)((u8*)param_1 + 8) = 0;
    *(u32*)((u8*)param_1 + 0xc) = 0;
}
#pragma dont_inline reset

extern "C" BOOL fn_8013647C(void);
extern "C" BOOL fn_8013647C(void)
{
    return TRUE;
}

extern "C" void fn_80136484(void* param_1, void* param_2) {
    if (param_2 != nullptr) {
        param_2 = (void*)((u8*)param_2 + 4);
    }
    *(void**)param_1 = param_2;
    *(u32*)((u8*)param_1 + 4) = 0;
    *(u32*)((u8*)param_1 + 8) = 0;
}

extern "C" void fn_801364A4(void* param_1) {
    fn_80167CD8((u8*)param_1 + 4, *(u32*)((u8*)param_1 + 8), *(u32*)((u8*)param_1 + 0xc));
    *(u32*)((u8*)param_1 + 0x18) = 0;
    u64 tmp = 0;
    *(u64*)((u8*)param_1 + 0x20) = tmp;
}

extern "C" void fn_801364F0(void) {
}

extern "C" void fn_801364F4(void* param_1) {
    ((void (*)(void*, void*))*(void**)((u8*)param_1 + 0x18))((u8*)param_1 + 4, (u8*)param_1 + 0x20);
}

extern "C" f64 fn_80136528(void* param_1, u32* param_2) {
    void** begin = *(void***)((u8*)param_1 + 4);
    u32 idx = *param_2;
    s32 count;
    if (begin == nullptr) {
        count = 0;
    } else {
        count = (s32)(*(u32*)((u8*)param_1 + 8) - (u32)begin) / 4;
    }
    if (idx >= count) {
        return 0.0;
    }
    void* elem = begin[idx];
    return ((f64 (*)(void*))(*(void***)elem)[7])(elem);
}

extern "C" Div_80136594 fn_801E2F18(int, int);
extern "C" f64 fn_801E997C(f64);
extern "C" f64 fn_80136594(Vec_801367EC* p, int* mode, f64 x) {
    VObj_801367EC** b = p->begin;
    int count = !b ? 0 : ((int)p->end - (int)b) / 4;
    if (count <= 1) return 0.0;
    int i = (int)fn_801E997C(b[0]->v5(x));
    switch (*mode) {
    case 0:
    case 3:
    default:
        if (i < 0) i = 0;
        else if (i >= count - 1) i = count - 2;
        break;
    case 1:
        i = fn_801E2F18(i, count - 1).rem;
        if (i < 0) i = count - 1 + i;
        break;
    case 2:
        if (count - 1 == 1) i = 0;
        else {
            int period = 2 * (count - 2);
            i = fn_801E2F18(i, period).rem;
            if (i < 0) i += period;
            if (i >= count - 1) i = period - i;
        }
        break;
    }
    i++;
    return b[i]->v5(x);
}

extern "C" void fn_80136700(void* param_1, f64 param_2, f64* param_3) {
    void** volatile end = *(void***)((u8*)param_1 + 8);
    void** volatile cur = *(void***)((u8*)param_1 + 4);
    f64 d = param_2 - *param_3;
    while (cur != end) {
        void* elem = *cur;
        cur++;
        ((void (*)(void*, f64))(*(void***)elem)[7])(elem, d);
    }
}

extern f64 lbl_80301830;
extern "C" f64 fn_801367EC(Vec_801367EC* p, f64* q, f64 x) {
    u32 n;
    f64 r;
    if (p->begin == 0) {
        n = 0;
    } else {
        n = p->end - p->begin;
    }
    if (n == 0) {
        return lbl_80301830;
    }
    Range_801367EC it = {p->begin, p->end};
    r = it.next()->v5(x);
    while (!it.done()) {
        r -= it.next()->v5(x);
    }
    r -= *q;
    return r;
}

extern "C" f64 fn_80136958(Vec_801367EC* p, f64* q, f64 x) {
    u32 n;
    f64 r;
    VObj_801367EC** b = p->begin;
    if (b == 0) {
        n = 0;
    } else {
        n = p->end - b;
    }
    if (n == 0) {
        return lbl_80301830;
    }
    Range_801367EC it;
    it.cur = b;
    it.end = p->end;
    Range_801367EC* pi = &it;
    r = pi->next()->v5(x);
    while (pi->cur != pi->end) {
        r /= pi->next()->v5(x);
    }
    r /= *q;
    return r;
}

extern "C" u32 fn_80136A68(void) {
    return 2;
}

extern "C" void fn_80136A70(void* param_1) {
    *(u32*)param_1 = 0;
    *(u32*)((u8*)param_1 + 4) = 0;
    *(u32*)((u8*)param_1 + 8) = 0;
}

extern "C" void fn_80136A84(void* p) {
    *(f64*)((u8*)p + 0x8) = *(f32*)&lbl_802FEAB0;
}

extern "C" void fn_80136A94(void) {}

extern "C" f64 fn_80136A98(void* p)
{
    return *(f64*)((u8*)p + 0x8);
}

extern "C" u32 fn_80136B14(void) {
    return 3;
}

extern "C" void fn_80136B1C(void* p, unsigned int q) {
    unsigned int a = q;
    unsigned int b = q;
    if (q != 0) {
        b = b + 0x40;
    }
    if (q != 0) {
        a = q + 8;
    }
    *(u32*)p = 0;
    *(u32*)((u8*)p + 4) = a;
    *(u32*)((u8*)p + 8) = b;
}

extern "C" void fn_80136B94(void* p) {
    switch (*(s8*)((u8*)p + 0x20)) {
    case 0:
    default:
        *(f64*)((u8*)p + 0x28) = 0.0;
        *(f64*)((u8*)p + 0x30) = 1.0;
        break;
    case 1:
        *(f64*)((u8*)p + 0x28) = 0.0;
        *(f64*)((u8*)p + 0x30) = -1.0;
        break;
    case 2:
        *(f64*)((u8*)p + 0x28) = *(f64*)((u8*)p + 0x8);
        *(f64*)((u8*)p + 0x30) = -1.0;
        break;
    case 3:
        *(f64*)((u8*)p + 0x28) = *(f64*)((u8*)p + 0x10);
        *(f64*)((u8*)p + 0x30) = -1.0;
        break;
    case 4:
        *(f64*)((u8*)p + 0x28) = 0.5 * (*(f64*)((u8*)p + 0x8) + *(f64*)((u8*)p + 0x10));
        *(f64*)((u8*)p + 0x30) = -1.0;
        break;
    }
}

#pragma fp_contract off
extern "C" f64 fn_80136C3C(u8* p, f64 x) {
    f64 origin = *(f64*)(p + 0x28);
    x = origin + *(f64*)(p + 0x30) * (x - origin) - *(f64*)(p + 8);
    if (x < 0.0) {
        u32 i = *(u32*)(p + 0x38);
        u32 tmp = 0;
        u32* entry = &lbl_80201F60[i];
        if (i >= 4) entry = &tmp;
        u32 func = *entry;
        if (!func) func = lbl_80201F60[0];
        x = ((f64 (*)(f64, f64))func)(x, *(f64*)(p + 0x18));
    } else if (x >= *(f64*)(p + 0x18)) {
        u32 i = *(u32*)(p + 0x3c);
        u32 tmp = 0;
        u32* entry = &lbl_80201F60[i];
        if (i >= 4) entry = &tmp;
        u32 func = *entry;
        if (!func) func = lbl_80201F60[0];
        x = ((f64 (*)(f64, f64))func)(x, *(f64*)(p + 0x18));
    }
    f64& start = *(f64*)(p + 8);
    f64& end = *(f64*)(p + 0x10);
    f64& first = *(f64*)(p + 0x48);
    f64& last = *(f64*)(p + 0x50);
    x += start;
    switch (*(s8*)(p + 0x21)) {
    default:
        return x < start ? first : last;
    case 2:
        return x < end ? first : last;
    case 3:
    midpoint:
        return x < 0.5 * (start + end) ? first : last;
    case 4:
        if (x < start) return first;
        if (x >= end) return last;
        switch (*(s32*)(p + 0x40)) {
        case 0:
        default:
            goto midpoint;
        case 1:
        case 3:
            return first + (x - start) * (last - first) / *(f64*)(p + 0x18);
        case 2:
            f64 h2, u, t, dx;
            dx = x - start;
            t = dx * (1.0 / (end - start));
            u = t - 1.0;
            h2 = (3.0 + -2.0 * t) * (t * t);
            return t * (u * dx) * lbl_80301830 + (dx * (u * u) * lbl_80301830 +
                ((1.0 - h2) * first + h2 * last));
        }
    }
}
#pragma fp_contract reset

#pragma dont_inline on
extern "C" void fn_80136EA0(void* p) {
    extern void* lbl_80292A64[];
    *(void**)p = lbl_80292BB4;
    *(f64*)((u8*)p + 0x8) = *(f32*)&lbl_802FEAB0;
    *(f64*)((u8*)p + 0x10) = *(f64*)((u8*)p + 0x8);
    *(f64*)((u8*)p + 0x18) = *(f64*)((u8*)p + 0x8);
    *(u8*)((u8*)p + 0x20) = 0;
    *(u8*)((u8*)p + 0x21) = 0;
    *(f64*)((u8*)p + 0x28) = *(f64*)((u8*)p + 0x8);
    *(f64*)((u8*)p + 0x30) = *(f64*)((u8*)p + 0x8);
    *(s32*)((u8*)p + 0x38) = 0;
    *(s32*)((u8*)p + 0x3c) = 0;
    *(s32*)((u8*)p + 0x40) = 0;
    *(void**)p = lbl_80292A64;
    *(s32*)((u8*)p + 0x44) = 0;
    *(s32*)((u8*)p + 0x48) = 0;
    *(f64*)((u8*)p + 0x50) = *(f32*)&lbl_802FEAB0;
    *(s32*)((u8*)p + 0x58) = 0;
}
#pragma dont_inline reset

extern "C" int fn_80136F18(void) {
    return 4;
}

extern "C" void fn_80136F20(void* p, unsigned int q) {
    unsigned int a = q;
    unsigned int b = q;
    if (q != 0) {
        b = b + 0x40;
    }
    if (q != 0) {
        a = q + 8;
    }
    *(u32*)p = 0;
    *(u32*)((u8*)p + 4) = a;
    *(u32*)((u8*)p + 8) = b;
}

extern "C" void fn_80136F50(void* p) {
    *(f64*)((u8*)p + 0x8) = *(f32*)&lbl_802FEAB0;
    *(f64*)((u8*)p + 0x10) = *(f64*)((u8*)p + 0x8);
    *(f64*)((u8*)p + 0x18) = *(f64*)((u8*)p + 0x8);
    *(u8*)((u8*)p + 0x20) = 0;
    *(u8*)((u8*)p + 0x21) = 0;
    *(s32*)((u8*)p + 0x38) = 0;
    *(s32*)((u8*)p + 0x3c) = 0;
    *(s32*)((u8*)p + 0x40) = 0;
    *(s32*)((u8*)p + 0x44) = 0;
    *(s32*)((u8*)p + 0x48) = 0;
    *(f64*)((u8*)p + 0x50) = *(f32*)&lbl_802FEAB0;
    *(s32*)((u8*)p + 0x58) = 0;
}

extern "C" void fn_80136F9C(u8* p) {
    switch (*(s8*)(p + 0x20)) {
    case 0:
    default:
        *(f64*)(p + 0x28) = 0.0;
        *(f64*)(p + 0x30) = 1.0;
        break;
    case 1:
        *(f64*)(p + 0x28) = 0.0;
        *(f64*)(p + 0x30) = -1.0;
        break;
    case 2:
        *(f64*)(p + 0x28) = *(f64*)(p + 0x8);
        *(f64*)(p + 0x30) = -1.0;
        break;
    case 3:
        *(f64*)(p + 0x28) = *(f64*)(p + 0x10);
        *(f64*)(p + 0x30) = -1.0;
        break;
    case 4:
        *(f64*)(p + 0x28) = 0.5 * (*(f64*)(p + 0x8) + *(f64*)(p + 0x10));
        *(f64*)(p + 0x30) = -1.0;
        break;
    }
    switch (*(s32*)(p + 0x40)) {
    case 0:
    default:
        *(void**)(p + 0x58) = (void*)fn_801375FC;
        break;
    case 1:
        *(void**)(p + 0x58) = (void*)fn_80137610;
        break;
    case 2:
        *(void**)(p + 0x58) = (void*)fn_80137644;
        break;
    case 3:
        *(void**)(p + 0x58) = (void*)fn_801376D0;
        if (*(u32*)(p + 0x48) == 2) {
            *(void**)(p + 0x58) = (void*)fn_80137610;
        }
        break;
    }
}


extern "C" f32 fn_801375FC(void* param_1, u32* param_2) {
    f32* table = *(f32**)((u8*)param_1 + 0x44);
    return table[param_2[4]];
}

#pragma fp_contract off
extern "C" f64 fn_80137610(void* param_1, f64* param_2) {
    f32* table = *(f32**)((u8*)param_1 + 0x44);
    u32 idx = ((u32*)param_2)[4];
    f64 a = table[idx];
    f64 b = table[idx + 1];
    return a + (b - a) * (param_2[0] - param_2[1]);
}
#pragma fp_contract reset
extern "C" f64 fn_80137644(void* param_1, f64* param_2) {
    return 0.0;
}

double fn_801376D0(u8* s, u8* t) {
    u32 i = *(u32*)(t + 0x10);
    f32* pts = *(f32**)(s + 0x44);
    f32* p = &pts[i];
    f64 p1 = pts[i];
    f64 p2 = p[1];
    f64 p0, p3;
    if (i == 0) {
        p3 = p[2];
        p0 = 2.0 * p1 - p2;
    } else if (i == *(u32*)(s + 0x48) - 2) {
        p0 = p[-1];
        p3 = 2.0 * p2 - p1;
    } else {
        p0 = p[-1];
        p3 = p[2];
    }
    f64 u = *(f64*)t - *(f64*)(t + 8);
    f64 u2 = u * u;
    f64 u3 = u2 * u;
    f64 v = 1.0 - u;
    return (2.0 / 3.0 + (0.5 * u3 - u2)) * p1 + (1.0 / 6.0) * (v * v * v * p0 + u3 * p3)
         + ((1.0 / 6.0) + 0.5 * (u + u2 - u3)) * p2;
}

#pragma dont_inline on
extern "C" void fn_801377A0(void* param_1) {
    u8* p = (u8*)param_1;
    void* vt2 = lbl_80292A08;
    *(void**)(p + 0x0) = lbl_80292BB4;
    *(f64*)(p + 0x8) = *(f32*)&lbl_802FEAB0;
    *(f64*)(p + 0x10) = *(f64*)(p + 0x8);
    *(f64*)(p + 0x18) = *(f64*)(p + 0x8);
    *(u8*)(p + 0x20) = 0;
    *(u8*)(p + 0x21) = 0;
    *(f64*)(p + 0x28) = *(f64*)(p + 0x8);
    *(f64*)(p + 0x30) = *(f64*)(p + 0x8);
    *(s32*)(p + 0x38) = 0;
    *(s32*)(p + 0x3c) = 0;
    *(s32*)(p + 0x40) = 0;
    *(void**)(p + 0x0) = vt2;
    *(s32*)(p + 0x44) = 0;
    *(s32*)(p + 0x48) = 0;
    *(s32*)(p + 0x4c) = 0;
    *(s32*)(p + 0x50) = *(s32*)(p + 0x4c);
    *(s32*)(p + 0x54) = *(s32*)(p + 0x4c);
    *(s32*)(p + 0x58) = 0;
}
#pragma dont_inline reset

extern "C" int fn_80137824(void) {
    return 5;
}

extern "C" void fn_8013782C(void* p, unsigned int q) {
    unsigned int a = q;
    unsigned int b = q;
    if (q != 0) {
        b = b + 0x40;
    }
    if (q != 0) {
        a = q + 8;
    }
    *(u32*)p = 0;
    *(u32*)((u8*)p + 4) = a;
    *(u32*)((u8*)p + 8) = b;
}

#pragma dont_inline on
extern "C" void fn_8013785C(void* param_1, s32 param_2, s32 param_3) {
    *(s32*)((u8*)param_1 + 0x44) = param_2;
    *(s32*)((u8*)param_1 + 0x48) = param_3;
    *(s32*)((u8*)param_1 + 0x4c) = *(s32*)((u8*)param_1 + 0x44);
    *(s32*)((u8*)param_1 + 0x50) = *(s32*)((u8*)param_1 + 0x44) + *(s32*)((u8*)param_1 + 0x48) * 8;
    *(s32*)((u8*)param_1 + 0x54) = *(s32*)((u8*)param_1 + 0x4c);
}
#pragma dont_inline reset

extern "C" void fn_8013788C(void* param_1) {
    *(f64*)((u8*)param_1 + 0x8) = *(f32*)&lbl_802FEAB0;
    *(f64*)((u8*)param_1 + 0x10) = *(f64*)((u8*)param_1 + 0x8);
    *(f64*)((u8*)param_1 + 0x18) = *(f64*)((u8*)param_1 + 0x8);
    *(u8*)((u8*)param_1 + 0x20) = 0;
    *(u8*)((u8*)param_1 + 0x21) = 0;
    *(s32*)((u8*)param_1 + 0x38) = 0;
    *(s32*)((u8*)param_1 + 0x3c) = 0;
    *(s32*)((u8*)param_1 + 0x40) = 0;
    *(s32*)((u8*)param_1 + 0x44) = 0;
    *(s32*)((u8*)param_1 + 0x48) = 0;
    *(s32*)((u8*)param_1 + 0x4c) = 0;
    *(s32*)((u8*)param_1 + 0x50) = *(s32*)((u8*)param_1 + 0x4c);
    *(s32*)((u8*)param_1 + 0x54) = *(s32*)((u8*)param_1 + 0x4c);
    *(s32*)((u8*)param_1 + 0x58) = 0;
}

extern "C" f64 fn_80138004(f32** obj, f64 x);
extern "C" void fn_801378E4(u8* p) {
    switch (*(s8*)(p + 0x20)) {
    case 0:
    default:
        *(f64*)(p + 0x28) = 0.0;
        *(f64*)(p + 0x30) = 1.0;
        break;
    case 1:
        *(f64*)(p + 0x28) = 0.0;
        *(f64*)(p + 0x30) = -1.0;
        break;
    case 2:
        *(f64*)(p + 0x28) = *(f64*)(p + 0x8);
        *(f64*)(p + 0x30) = -1.0;
        break;
    case 3:
        *(f64*)(p + 0x28) = *(f64*)(p + 0x10);
        *(f64*)(p + 0x30) = -1.0;
        break;
    case 4:
        *(f64*)(p + 0x28) = 0.5 * (*(f64*)(p + 0x8) + *(f64*)(p + 0x10));
        *(f64*)(p + 0x30) = -1.0;
        break;
    }
    switch (*(s32*)(p + 0x40)) {
    case 0:
    default:
        *(void**)(p + 0x58) = (void*)fn_80137F4C;
        break;
    case 1:
        *(void**)(p + 0x58) = (void*)fn_80137F58;
        break;
    case 2:
        *(void**)(p + 0x58) = (void*)fn_80137F88;
        break;
    case 3:
        *(void**)(p + 0x58) = (void*)fn_80138004;
        if (*(u32*)(p + 0x48) == 2) {
            *(void**)(p + 0x58) = (void*)fn_80137F58;
        }
        break;
    }
}

extern "C" f32 fn_80137F4C(void* param_1) {
    return *(f32*)(*(u8**)((u8*)param_1 + 0x54) - 4);
}

extern "C" f64 fn_80137F58(void* p, f32 x) {
    f32* q = *(f32**)((u8*)p + 0x54);
    return q[-1] + ((f64)q[1] - q[-1]) * ((f64)x - q[-2]) / ((f64)q[0] - q[-2]);
}

extern "C" f64 fn_80137F88(void* p, f32 x) {
    f32* q = *(f32**)((u8*)p + 0x54);
    f64 dx = (f64)x - q[-2];
    f64 t = dx * (1.0 / ((f64)q[0] - q[-2]));
    f64 tt = t * t;
    f64 h2 = (3.0 + -2.0 * t) * tt;
    f64 u = t - 1.0;
    f64 h1 = 1.0 - h2;
    f64 uu = u * u;
    f64 b = t * (u * dx);
    f64 a = dx * uu;
    return b * 0.0 + (a * 0.0 + (h1 * q[-1] + h2 * q[1]));
}

#pragma fp_contract off
extern "C" f64 fn_80138004(f32** obj, f64 x) {
    f32* p = obj[21];
    int right = obj[20] - p;
    int left = p - obj[19];
    f64 d = p[0], c = p[-2], y1 = p[-1], y2 = p[1];
    f64 f, a, b, e, y3, y0;
    switch (left) {
    case 2:
        e = p[2];
        y3 = p[3];
        b = 2.0 * c - d;
        a = 2.0 * c - e;
        y0 = 2.0 * y1 - y2;
        switch (right) {
        case 2:
        case 4:
            f = 2.0 * e - d;
            break;
        default:
            f = p[4];
        }
        break;
    case 4:
        b = p[-4];
        y0 = p[-3];
        a = 2.0 * b - c;
        switch (right) {
        case 2:
            e = 2.0 * d - c;
            f = 2.0 * d - b;
            y3 = 2.0 * y2 - y1;
            break;
        case 4:
            e = p[2];
            y3 = p[3];
            f = 2.0 * e - d;
            break;
        default:
            y3 = p[3];
            e = p[2];
            f = p[4];
        }
        break;
    default:
        y0 = p[-3];
        b = p[-4];
        a = p[-6];
        switch (right) {
        case 2:
            e = 2.0 * d - c;
            f = 2.0 * d - b;
            y3 = 2.0 * y2 - y1;
            break;
        case 4:
            e = p[2];
            y3 = p[3];
            f = 2.0 * e - d;
            break;
        default:
            y3 = p[3];
            e = p[2];
            f = p[4];
        }
        break;
    }
    f64 inv = 1.0 / (d - c);
    f64 l = (d - x) * inv;
    f64 r = (x - c) * inv;
    l /= d - b;
    r /= e - c;
    f64 u = (d - x) * l;
    f64 v = (x - b) * l + (e - x) * r;
    f64 w = (x - c) * r;
    u /= d - a;
    v /= e - b;
    w /= f - c;
    return (x - c) * w * y3 + (((x - b) * v + (f - x) * w) * y2 +
           ((d - x) * u * y0 + ((x - a) * u + (e - x) * v) * y1));
}
#pragma fp_contract reset

#pragma dont_inline on
extern "C" void fn_801382A8(void* param_1) {
    *(void**)param_1 = lbl_80292BB4;
    *(f64*)((u8*)param_1 + 0x8) = lbl_802FEAB0[0];
    *(f64*)((u8*)param_1 + 0x10) = *(f64*)((u8*)param_1 + 0x8);
    *(f64*)((u8*)param_1 + 0x18) = *(f64*)((u8*)param_1 + 0x8);
    *(u8*)((u8*)param_1 + 0x20) = 0;
    *(u8*)((u8*)param_1 + 0x21) = 0;
    *(f64*)((u8*)param_1 + 0x28) = *(f64*)((u8*)param_1 + 0x8);
    *(f64*)((u8*)param_1 + 0x30) = *(f64*)((u8*)param_1 + 0x8);
    *(u32*)((u8*)param_1 + 0x38) = 0;
    *(u32*)((u8*)param_1 + 0x3c) = 0;
    *(void**)param_1 = lbl_80292974;
    *(u32*)((u8*)param_1 + 0x40) = 0;
    *(u32*)((u8*)param_1 + 0x44) = 0;
    *(u32*)((u8*)param_1 + 0x48) = 0;
    *(u32*)((u8*)param_1 + 0x4c) = 0;
    *(u32*)((u8*)param_1 + 0x50) = *(u32*)((u8*)param_1 + 0x48);
    *(u32*)((u8*)param_1 + 0x54) = *(u32*)((u8*)param_1 + 0x4c);
    *(u32*)((u8*)param_1 + 0x58) = *(u32*)((u8*)param_1 + 0x50);
    *(u32*)((u8*)param_1 + 0x5c) = *(u32*)((u8*)param_1 + 0x4c);
    *(u32*)((u8*)param_1 + 0x60) = *(u32*)((u8*)param_1 + 0x50);
}
#pragma dont_inline reset

extern "C" u32 fn_80138340(void) {
    return 6;
}

extern "C" void fn_80138348(void* param_1, unsigned int param_2) {
    if (param_2 != 0) {
        param_2 = param_2 + 8;
    }
    *(u32*)param_1 = 0;
    *(u32*)((u8*)param_1 + 4) = param_2;
    *(u32*)((u8*)param_1 + 8) = 0;
}

#pragma dont_inline on
extern "C" void fn_80138368(void* param_1, u32 param_2, u32 param_3, u32 param_4) {
    u32 temp0, temp1, temp2;
    
    *(u32*)((u8*)param_1 + 0x40) = param_2;
    *(u32*)((u8*)param_1 + 0x44) = param_3;
    *(u32*)((u8*)param_1 + 0x48) = param_4;
    
    temp2 = *(u32*)((u8*)param_1 + 0x48);
    temp0 = *(u32*)((u8*)param_1 + 0x40);
    *(u32*)((u8*)param_1 + 0x4c) = temp0;
    *(u32*)((u8*)param_1 + 0x50) = temp2;
    
    temp1 = *(u32*)((u8*)param_1 + 0x48);
    temp0 = *(u32*)((u8*)param_1 + 0x44);
    temp2 = *(u32*)((u8*)param_1 + 0x40);
    *(u32*)((u8*)param_1 + 0x54) = temp2 + temp0 * temp1 * 4;
    *(u32*)((u8*)param_1 + 0x58) = temp1;
    
    *(u32*)((u8*)param_1 + 0x5c) = *(u32*)((u8*)param_1 + 0x4c);
    *(u32*)((u8*)param_1 + 0x60) = *(u32*)((u8*)param_1 + 0x50);
}
#pragma dont_inline reset

extern "C" void fn_801383B8(void* param_1) {
    *(f64*)((u8*)param_1 + 0x8) = *(f32*)&lbl_802FEAB0;
    *(f64*)((u8*)param_1 + 0x10) = *(f64*)((u8*)param_1 + 0x8);
    *(f64*)((u8*)param_1 + 0x18) = *(f64*)((u8*)param_1 + 0x8);
    *(u8*)((u8*)param_1 + 0x20) = 0;
    *(u8*)((u8*)param_1 + 0x21) = 0;
    *(u32*)((u8*)param_1 + 0x38) = 0;
    *(u32*)((u8*)param_1 + 0x3c) = 0;
    *(u32*)((u8*)param_1 + 0x40) = 0;
    *(u32*)((u8*)param_1 + 0x44) = 0;
    *(u32*)((u8*)param_1 + 0x48) = 0;
    u32 temp = *(u32*)((u8*)param_1 + 0x48);
    *(u32*)((u8*)param_1 + 0x4c) = 0;
    *(u32*)((u8*)param_1 + 0x50) = temp;
    *(u32*)((u8*)param_1 + 0x54) = *(u32*)((u8*)param_1 + 0x4c);
    *(u32*)((u8*)param_1 + 0x58) = *(u32*)((u8*)param_1 + 0x50);
    *(u32*)((u8*)param_1 + 0x5c) = *(u32*)((u8*)param_1 + 0x4c);
    *(u32*)((u8*)param_1 + 0x60) = *(u32*)((u8*)param_1 + 0x50);
}

extern "C" void fn_80138424(void* p) {
    switch (*(s8*)((u8*)p + 0x20)) {
    case 0:
    default:
        *(f64*)((u8*)p + 0x28) = 0.0;
        *(f64*)((u8*)p + 0x30) = 1.0;
        break;
    case 1:
        *(f64*)((u8*)p + 0x28) = 0.0;
        *(f64*)((u8*)p + 0x30) = -1.0;
        break;
    case 2:
        *(f64*)((u8*)p + 0x28) = *(f64*)((u8*)p + 0x8);
        *(f64*)((u8*)p + 0x30) = -1.0;
        break;
    case 3:
        *(f64*)((u8*)p + 0x28) = *(f64*)((u8*)p + 0x10);
        *(f64*)((u8*)p + 0x30) = -1.0;
        break;
    case 4:
        *(f64*)((u8*)p + 0x28) = 0.5 * (*(f64*)((u8*)p + 0x8) + *(f64*)((u8*)p + 0x10));
        *(f64*)((u8*)p + 0x30) = -1.0;
        break;
    }
}

extern "C" void fn_80138AB4(void) {}

extern "C" f64 fn_80138AB8(f64 a, f64 b) {
    f64 r = fn_801E9FA0(a, b);
    if (r < 0.0) {
        r += b;
    }
    return r;
}

extern "C" f64 fn_80138AF4(f64 a, f64 b) {
    if (a <= 0.0) {
        return 0.0;
    }
    if (b <= a) {
        return a;
    }
    return b;
}

void fn_80138B7C(void*, It_80138B20, It_80138B20, It_80138B20, void*, Tag_80138B20);
extern "C" void fn_80138B7C(void*, It_80138B20, It_80138B20, It_80138B20, void*, Tag_80138B20);
extern "C" It_80138B20 fn_80138B20(It_80138B20* a, It_80138B20* b, It_80138B20* c, void* d) {
    Tag_80138B20 t;
    return fn_80138B7C(*a, *b, *c, d, t);
}

extern "C" It_80138B20 fn_80138B7C(It_80138B20 first, It_80138B20 last, It_80138B20 current, void* value, Tag_80138B20 less) {
    const f64& val = *(f64*)value;
    return (current == last || less(val, *current)) ? findUpperBound_end(first, current, val, less)
                                                    : findUpperBound_begin(current, last, val, less);
}
extern "C" HermiteIter fn_80138DA8(HermiteIter a, HermiteIter b, HermiteIter c, void* d) {
    Tag_80138B20 t;
    return fn_80138E2C(a, b, c, d, t);
}

#pragma scheduling 750
extern "C" HermiteIter fn_80138E2C(HermiteIter first, HermiteIter last, HermiteIter current, void* value, Tag_80138B20 less) {
    const f64& val = *(f64*)value;
    return (current == last || less(val, *current)) ? findUpperBound_end(first, current, val, less)
                                                    : findUpperBound_begin(current, last, val, less);
}
#pragma scheduling reset
extern void* lbl_80292974[];
extern "C" void* fn_80139110(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292974;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292BB4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292A08[];
extern "C" void* fn_8013916C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292A08;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292BB4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292A64[];
extern "C" void* fn_801391C8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292A64;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292BB4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292AC4[];
extern "C" void* fn_80139224(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292AC4;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292BB4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292B14[];
extern "C" void* fn_80139280(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292B14;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292BB4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_801392DC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292B94;
        if ((u32)ptr + 4 != 0) {
            if ((u32)ptr + 4 != 0) {
                fn_80167BB0((u8*)ptr + 4, 0);
            }
        }
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80292BB4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

// std::upper_bound
extern "C" PairIter fn_80139364(PairIter first, PairIter last, const f64& val, LessF64 less) {
    s32 len = PairIter_distance(first, last);
    while (len > 0) {
        s32 half = len / 2;
        PairIter mid = first;
        mid += half;
        if (!less(val, *mid)) {
            first = ++mid;
            len = len - (half + 1);
        } else {
            len = half;
        }
    }
    return first;
}

extern "C" HermiteIter fn_801393E4(HermiteIter first, HermiteIter last, const f64& val, LessF64 less) {
    s32 len = HermiteIter_distance(first, last);
    while (len > 0) {
        s32 half = len / 2;
        HermiteIter mid = first;
        mid += half;
        if (!less(val, *mid)) {
            first = ++mid;
            len = len - (half + 1);
        } else {
            len = half;
        }
    }
    return first;
}

extern "C" void fn_8013A424(void**, u32*);
extern "C" void* fn_80139950(u8*, u32, u32);
extern "C" void* fn_801399E4(void*, u32);
extern "C" void fn_80167CB8(void*, void*, void**);
#pragma push
#pragma dont_inline on
#pragma use_lmw_stmw off
extern "C" void fn_8013949C(void* self, void* block, void* control) {
    u32 data[4];
    const Attributes_8013949C& attrs = ((Block_8013949C*)self)->function->getAttributes();
    void** list = attrs.list;
    u8* range = attrs.range;
    u32* value = attrs.value;
    u8* start = *(u8**)block;
    u8* end = start + *(u32*)start;
    u8* next = start + ((*(u16*)(start + 6) + 3) & ~3);
    next += 8;
    while (next < end) {
        void* iter = next;
        fn_8013A424(&iter, data);
        u32* p = (u32*)data[2];
        switch (data[1]) {
        case 1:
            ((Block_8013949C*)self)->parse(data, control);
            break;
        case 16:
            if (list) {
                u32 count = *p;
                u32* cursor = p + 1;
                for (; count; --count) {
                    u32 len = *cursor;
                    void** found = (void**)fn_80139950((u8*)control, (u32)(cursor + 1), len);
                    if (found) {
                        void* item = found[5];
                        fn_80167CB8(list, list[2], &item);
                    }
                    cursor = (u32*)(((len + 3) & ~3) + (u32)cursor);
                    ++cursor;
                }
            }
            break;
        case 17:
            if (list) {
                u32* cursor = p;
                u32 count = *p;
                for (; count--; ++cursor) {
                    void** found = (void**)fn_801399E4(control, *cursor);
                    if (found) {
                        void* item = found[5];
                        fn_80167CB8(list, list[2], &item);
                    }

                }
            }
            break;
        case 18:
            if (range) fn_80136404((f64*)range, ((f32*)p)[0], ((f32*)p)[1]);
            break;
        case 19:
            if (range) range[0x18] = *p;
            break;
        case 20:
            if (range) range[0x19] = *p;
            break;
        case 21:
            if (range) {
                u32 a = ((u16*)p)[0], b = ((u16*)p)[1];
                ((u32*)range)[12] = a;
                ((u32*)range)[13] = b;
            }
            break;
        case 22:
            if (value) *value = *p;
            break;
        }
        next = (u8*)data[3];
    }
    ((Block_8013949C*)self)->function->prepare();
}
#pragma pop
extern "C" void fn_801396C0(u32* dst, u32* src) {
    *dst = *src;
}

extern "C" void fn_801396CC(u32* dst, u32* src) {
    *dst = *src;
}

extern char lbl_80201F70[];
extern "C" void fn_801396D8(f64* dst, f32* src) {
    *dst = *src;
}

extern "C" void fn_801396E4(f64* dst, f32* src) {
    *dst = *src;
}

extern "C" void fn_801396F0(f64* dst, f32* src) {
    *dst = *src;
}

extern "C" void fn_801396FC(f64* dst, f32* src) {
    *dst = *src;
}

extern "C" void fn_80139708(f64* dst, f32* src) {
    *dst = *src;
}

extern "C" void fn_80139714(void* param_1, void* param_2) {
    f64 v;
    u32* p = *(u32**)((char*)param_2 + 8);
    char* e = lbl_80201F70 + *p * 8;
    (*(void (**)(f64*, void*))(e + 4))(&v, p + 1);
    *(u32*)((char*)param_1 + 0x30) = *(u32*)e;
    *(f64*)((char*)param_1 + 0x38) = v;
}

extern "C" void fn_80139780(void* param_1, void* param_2) {
    *(f64*)((char*)param_1 + 0x20) = **(f32**)((char*)param_2 + 8);
}

extern "C" void fn_80139790(void* param_1, void* param_2) {
    f32* p = *(f32**)((char*)param_2 + 8);
    f32 y = p[1];
    *(f64*)((char*)param_1 + 0x60) = p[0];
    *(f64*)((char*)param_1 + 0x68) = y;
}

extern "C" void fn_801397A8(void* param_1, void* param_2) {
    f32* p = *(f32**)((char*)param_2 + 8);
    *(f64*)((char*)param_1 + 0x68) = p[0];
    s32 v = ((s32*)p)[1];
    *(f32**)((char*)param_1 + 0x5c) = p + 2;
    *(s32*)((char*)param_1 + 0x60) = v;
}

extern "C" void fn_801397C8(void* param_1, void* param_2) {
    fn_8013785C((u8*)param_1 + 0x18, (s32)(*(s32**)((u8*)param_2 + 8) + 1), **(s32**)((u8*)param_2 + 8));
}

extern "C" void fn_801397F8(void* param_1, void* param_2) {
    u32* p = *(u32**)((u8*)param_2 + 8);
    u32 v = *p;
    u8* q = (u8*)param_1 + 0x18;
    fn_80138368(q, (u32)(p + 1), v & 0xfffffff, v >> 0x1c);
}

extern u8 lbl_80292CD8[];
extern "C" void fn_801679DC(void*, int);
extern "C" void fn_8015AB1C(void*);
extern "C" void fn_80167A44(void*, void*, void*);
extern "C" void fn_80139830(void** p) {
    p[0] = lbl_80292CD8;
    p[1] = 0;
    p[3] = 0;
    p[4] = 0;
    p[2] = 0;
    p[3] = &p[3];
    p[4] = &p[3];
}

extern "C" void* fn_80139860(u8* p, s16 del) {
    if (p) {
        *(u8**)p = lbl_80292CD8;
        if (p + 8) {
            fn_801679DC(p + 8, 0);
        }
        if (del > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_801398CC(u8* p) {
    u8* node;
    u8* head = p + 0xc;
    u8* it[3];
    it[2] = head;
    it[1] = head;
    while (*(u32*)(p + 8) != 0) {
        node = *(u8**)(head + 4) - 0xc;
        fn_80167A44(it, p + 8, node + 0xc);
        (*(VObj_801398CC**)(p + 4))->v2(node);
    }
}

extern "C" void fn_8013A388(void** a, void** b, void** c, u32 d);
#pragma dont_inline on
extern "C" void* fn_80139950(u8* self, u32 a, u32 b) {
    u32 key[2];
    void* first[2];
    void* last[2];
    void* res[2];
    void* tmp[2];
    void* end = self + 0xc;
    void* head = *(void**)(self + 0xc);
    key[0] = a;
    key[1] = b;
    first[0] = head;
    first[1] = end;
    last[0] = end;
    last[1] = end;
    fn_8013A388(res, first, last, (u32)key);
    tmp[0] = res[0];
    if (tmp[0] != end) return (u8*)tmp[0] - 0xc;
    return 0;
}
#pragma dont_inline reset

extern "C" void* fn_801399E4(void* list, u32 index)
{
    struct Iter {
        void** p;
    };
    if (index >= *(u32*)((char*)list + 0x8)) {
        return 0;
    }
    Iter a;
    a.p = *(void***)((char*)list + 0xc);
    Iter b = a;
    void** cur = b.p;
    for (; index != 0; index--) {
        cur = (void**)*cur;
    }
    return (char*)cur - 0xc;
}

extern void* lbl_80292CAC[];
extern "C" void* fn_80139A60(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292CAC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#pragma opt_propagation off
extern "C" Base_80139AA8* fn_80139AA8(void*, Block_80139AA8** block) {
    u16 type = (*block)->type;
    switch (type) {
    case 1: {
        Base_80139AA8* obj = (Base_80139AA8*)::operator new(0x40);
        if (obj) {
            u16 length;
            void* data;
            Block_80139AA8* header = *block;
            Base_80139AA8* result = obj;
            length = header->length;
            data = 0;
            if (length) data = header + 1;
            obj->data = data;
            obj->length = length;
            obj->vtable = lbl_80292EC4;
            obj->unkC = 0;
            obj->unk10 = 0;
            obj->body = result + 1;
            result->vtable = lbl_80292EB4;
            fn_80136418(result + 1);
            obj = result;
        }
        return obj;
    }
    case 2: {
        Base_80139AA8* obj = (Base_80139AA8*)::operator new(0x28);
        if (obj) {
            u16 length;
            void* data;
            Block_80139AA8* header = *block;
            Base_80139AA8* result = obj;
            length = header->length;
            data = 0;
            if (length) data = header + 1;
            obj->data = data;
            obj->length = length;
            obj->vtable = lbl_80292EC4;
            obj->unkC = 0;
            obj->unk10 = 0;
            obj->body = result + 1;
            result->vtable = lbl_80292E70;
            fn_80136A40(result + 1);
            obj = result;
        }
        return obj;
    }
    case 3: {
        Base_80139AA8* obj = (Base_80139AA8*)::operator new(0x70);
        if (obj) {
            u16 length;
            void* data;
            Block_80139AA8* header = *block;
            Base_80139AA8* result = obj;
            length = header->length;
            data = 0;
            if (length) data = header + 1;
            obj->data = data;
            obj->length = length;
            obj->vtable = lbl_80292EC4;
            obj->unkC = 0;
            obj->unk10 = 0;
            obj->body = result + 1;
            result->vtable = lbl_80292E2C;
            fn_80136AA0(result + 1);
            obj = result;
        }
        return obj;
    }
    case 4: {
        Base_80139AA8* obj = (Base_80139AA8*)::operator new(0x78);
        if (obj) {
            u16 length;
            void* data;
            Block_80139AA8* header = *block;
            Base_80139AA8* result = obj;
            length = header->length;
            data = 0;
            if (length) data = header + 1;
            obj->data = data;
            obj->length = length;
            obj->vtable = lbl_80292EC4;
            obj->unkC = 0;
            obj->unk10 = 0;
            obj->body = result + 1;
            result->vtable = lbl_80292DE4;
            fn_80136EA0(result + 1);
            obj = result;
        }
        return obj;
    }
    case 5: {
        Base_80139AA8* obj = (Base_80139AA8*)::operator new(0x78);
        if (obj) {
            u16 length;
            void* data;
            Block_80139AA8* header = *block;
            Base_80139AA8* result = obj;
            length = header->length;
            data = 0;
            if (length) data = header + 1;
            obj->data = data;
            obj->length = length;
            obj->vtable = lbl_80292EC4;
            obj->unkC = 0;
            obj->unk10 = 0;
            obj->body = result + 1;
            result->vtable = lbl_80292DA4;
            fn_801377A0(result + 1);
            obj = result;
        }
        return obj;
    }
    case 6: {
        Base_80139AA8* obj = (Base_80139AA8*)::operator new(0x80);
        if (obj) {
            u16 length;
            void* data;
            Block_80139AA8* header = *block;
            Base_80139AA8* result = obj;
            length = header->length;
            data = 0;
            if (length) data = header + 1;
            obj->data = data;
            obj->length = length;
            obj->vtable = lbl_80292EC4;
            obj->unkC = 0;
            obj->unk10 = 0;
            obj->body = result + 1;
            result->vtable = lbl_80292D58;
            fn_801382A8(result + 1);
            obj = result;
        }
        return obj;
    }
    default:
        return 0;
    }
}
#pragma opt_propagation reset
extern "C" void fn_80139DB0(void* param_1, fn_80139DB0_Obj* param_2) {
    if (param_2 != nullptr) {
        param_2->fn_0(1);
    }
}

inline void* operator new(unsigned long, void* p) { return p; }

struct Base_802911A0 {
    void* vt;
    Base_802911A0() { vt = (void*)lbl_802911A0; }
    void setVt(void* v) { vt = v; }
};
struct Obj_80139DEC : Base_802911A0 {
    u32 val;
    Obj_80139DEC(u32 v) { vt = (void*)lbl_80292C80; val = v; }
};

extern "C" void fn_80139DEC(void** param_1, u32 param_2) {
    Obj_80139DEC* o = (Obj_80139DEC*)param_1;
    o->setVt((void*)lbl_802911A0);
    o->setVt((void*)lbl_80292C80);
    o->val = param_2;
}

extern "C" void fn_80167880(void*, int);
extern char lbl_80292C80[];
extern "C" void* fn_80139E0C(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80292C80;
        fn_80167880(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" int fn_801E3C54(const void*, const void*, u32);
extern "C" char lbl_80301880[4];
extern void* lbl_80292D58[];
extern void* lbl_80292EC4[];
extern void* lbl_80292974[];
extern void* lbl_80292EB4[];
extern void* lbl_80292B94[];
extern "C" u8 fn_8013A48C(void* p, u32 x);
extern "C" void fn_80167BB0(void* p, u32 x);
extern "C" BOOL fn_80139E6C(void* param_1, u8** param_2, u32* param_3) {
    u8* p = *param_2;
    *param_2 = p + 0x10;
    *param_3 = *(u32*)(p + 0xc);
    if (fn_801E3C54(p, lbl_80301880, 4) != 0) {
        return FALSE;
    }
    if (*(u16*)(p + 4) != 0xFEFF) {
        return FALSE;
    }
    u32 n = *(u16*)(p + 6);
    if (n < 2) {
        return FALSE;
    }
    return n <= 0x100;
}



extern "C" void fn_8013949C(void*, void*, void*);
extern "C" bool fn_80139F08(void* self, const void** ppData, u32* puBlock, u32 flags) {
    ParseBlock_8013B178 ob;
    const void* raw = *ppData;
    ob.raw = (const Block_8013B178*)raw;
    *ppData = (const u8*)raw + *(const u32*)raw;
    *puBlock = *(const u32*)ob.raw;
    u8* control = *(u8**)((u8*)self + 4);
    if (flags & 0x10) {
        u16 idSize = *(const u16*)((const u8*)ob.raw + 6);
        const void* id = NULL;
        if (idSize != 0) {
            id = (const u8*)ob.raw + 8;
        }
        if (fn_80139950(control, (u32)id, idSize) != NULL) {
            return true;
        }
    }
    if (flags & 0x20) {
        return true;
    }
    Factory_8013B178* factory = *(Factory_8013B178**)(control + 4);
    if (factory == NULL) {
        return false;
    }
    void* obj = factory->create(&ob.raw);
    if (obj == NULL) {
        return (flags & 0x40) != 0;
    }
    fn_8013949C(obj, &ob, control);
    listPushBack_80139F08((List_8013B178*)(control + 8), (u8*)obj + 0xc);
    return true;
}

#pragma dont_inline on
extern "C" void* fn_8013A024(struct Obj_8013A024* obj, s16 param_2) {
    if (obj != nullptr) {
        obj->m_0x8 = lbl_80292D58;
        if (&obj->m_0x18 != nullptr) {
            obj->m_0x18 = lbl_80292974;
            fn_8013635C(&obj->m_0x18, 0);
        }
        if (obj != nullptr) {
            obj->m_0x8 = lbl_80292EC4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(obj);
        }
    }
    return obj;
}

extern void* lbl_80292DA4[];
extern "C" void* fn_8013A0B0(struct Obj_8013A024* obj, s16 param_2) {
    if (obj != nullptr) {
        obj->m_0x8 = lbl_80292DA4;
        if (&obj->m_0x18 != nullptr) {
            obj->m_0x18 = lbl_80292A08;
            fn_8013635C(&obj->m_0x18, 0);
        }
        if (obj != nullptr) {
            obj->m_0x8 = lbl_80292EC4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(obj);
        }
    }
    return obj;
}

extern void* lbl_80292DE4[];
extern "C" void* fn_8013A13C(struct Obj_8013A024* obj, s16 param_2) {
    if (obj != nullptr) {
        obj->m_0x8 = lbl_80292DE4;
        if (&obj->m_0x18 != nullptr) {
            obj->m_0x18 = lbl_80292A64;
            fn_8013635C(&obj->m_0x18, 0);
        }
        if (obj != nullptr) {
            obj->m_0x8 = lbl_80292EC4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(obj);
        }
    }
    return obj;
}

extern void* lbl_80292E2C[];
extern "C" void* fn_8013A1C8(struct Obj_8013A024* obj, s16 param_2) {
    if (obj != nullptr) {
        obj->m_0x8 = lbl_80292E2C;
        if (&obj->m_0x18 != nullptr) {
            obj->m_0x18 = lbl_80292AC4;
            fn_8013635C(&obj->m_0x18, 0);
        }
        if (obj != nullptr) {
            obj->m_0x8 = lbl_80292EC4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(obj);
        }
    }
    return obj;
}

extern void* lbl_80292E70[];
extern "C" void* fn_8013A254(struct Obj_8013A024* obj, s16 param_2) {
    if (obj != nullptr) {
        obj->m_0x8 = lbl_80292E70;
        if (&obj->m_0x18 != nullptr) {
            obj->m_0x18 = lbl_80292B14;
            fn_8013635C(&obj->m_0x18, 0);
        }
        if (obj != nullptr) {
            obj->m_0x8 = lbl_80292EC4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(obj);
        }
    }
    return obj;
}

#pragma dont_inline reset
extern "C" void* fn_8013A2E0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((u8*)ptr + 8) = lbl_80292EB4;
        if ((u8*)ptr + 0x18 != nullptr) {
            *(void**)((u8*)ptr + 0x18) = lbl_80292B94;
            if ((u8*)ptr + 0x1c != nullptr) {
                fn_80167BB0((u8*)ptr + 0x1c, 0);
            }
        }
        fn_8013635C((u8*)ptr + 0x18, 0);
        if (ptr != nullptr) {
            *(void**)((u8*)ptr + 8) = lbl_80292EC4;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_80292D58[];
extern void* lbl_80292EB4[];
extern void* lbl_80292B94[];
extern "C" u8 fn_8013A48C(void* p, u32 x);
extern "C" void fn_80167BB0(void* p, u32 x);
extern "C" void* fn_80167818(void* x, void* y, void* z, u32 w);
extern void* lbl_80292EC4[];
extern "C" void fn_8013A388(void** a, void** b, void** c, u32 d) {
    while (iterNe_8013A388(*(Iter_8013A388*)c, *(Iter_8013A388*)b) && !fn_8013A48C((u8*)*b - 0xc, d)) {
        *b = *(void**)*b;
    }
    *a = *b;
}

extern void* lbl_80293028[];
extern "C" void* fn_8013A5EC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)((u8*)ptr + 8) = lbl_80293028;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8013A880(u8* p);
extern "C" u8 fn_8013A634(Obj_8013AA24* self, u32 frames) {
    bool waited = false;
    while (true) {
        if (self->flags & 0x8000) {
            switch (self->state) {
            case 8:
                break;
            case 2:
            case 4:
                self->state = 8;
                if (self->started) {
                    self->end();
                }
                break;
            case 1:
            default:
                break;
            }
            return 1;
        }
        if (self->state == 8) {
            self->begin();
            self->state = 2;
        }
        if ((self->control != NULL && self->control->suspend > 0) || self->suspend > 0) {
            if (self->started) {
                self->state = 4;
                self->wait(frames);
            }
            return 1;
        }
        while (true) {
            u8* command = self->nextCommand;
            self->command = command;
            if (command == NULL) {
                if (self->started) {
                    if (!waited) {
                        self->wait(0);
                    }
                    self->started = false;
                    self->state = 1;
                    self->end();
                }
                return 0;
            }
            if (!self->started) {
                self->started = true;
                self->begin();
            }
            self->state = 2;
            if (self->waitFrames == 0) {
                fn_8013A880((u8*)self);
                if (self->waitFrames == 0) {
                    break;
                }
            }
            waited = true;
            u32 left = self->waitFrames;
            if (frames >= left) {
                frames -= left;
                self->waitFrames = 0;
                self->wait(left);
            } else {
                self->waitFrames = left - frames;
                self->wait(frames);
                return 1;
            }
        }
    }
}

extern "C" void fn_8013A424(void** a, u32* b) {
    void* r = fn_80167818(a[0], b, b + 1, 0);
    u32 n = *b;
    if (n == 0) {
        ((void**)b)[2] = 0;
        ((void**)b)[3] = r;
    } else {
        ((void**)b)[2] = r;
        ((void**)b)[3] = (u8*)r + ((n + 3) & ~3);
    }
}

extern "C" void fn_8013A86C(void) {}

extern "C" void fn_8013A870(void) {}

extern "C" void fn_8013A874(void) {}

extern "C" void fn_8013A878(void) {}

extern "C" void fn_8013A87C(void) {}

extern const u32 lbl_80301888;
extern "C" void fn_8013B368(u32**, u8*);
extern "C" void fn_8013B3B4(u32**, Chunk_8013B368*);
extern "C" void fn_8013AA24(u8*, int, u8*, u32);
extern "C" void fn_8013A880(u8* p) {
    u32* src = *(u32**)(p + 0x24);
    Chunk_8013B368 cmd;
    fn_8013B368(&src, (u8*)&cmd);
    u8 type = cmd.type;
    u32 size = cmd.size;
    u8* data = cmd.data;
    u8* end = cmd.end;
    *(u8**)(p + 0x28) = end;
    switch (type) {
    case 0: break;
    case 1:
        switch ((u8)(size >> 16)) {
        case 1: *(u16*)(p + 0x1C) |= (u16)size; break;
        case 2: *(u16*)(p + 0x1C) &= (u16)size; break;
        case 3: *(u16*)(p + 0x1C) ^= (u16)size; break;
        }
        break;
    case 2:
        *(u32*)(p + 0x2C) = size;
        break;
    case 3: {
        s32 offset = size;
        if (size & 0x800000) offset |= lbl_80301888;
        *(u8**)(p + 0x28) = *(u8**)(p + 0x24) + offset;
        break;
    }
    case 4: {
        s32 offset = size;
        if (size & 0x800000) offset |= lbl_80301888;
        *(u32*)(p + 0x20) += offset;
        break;
    }
    case 0x80: {
        u32* ptr = 0;
        while (data < end) {
            ptr = (u32*)data;
            Chunk_8013B368 chunk;
            fn_8013B3B4(&ptr, &chunk);
            u32 id = *(u32*)&chunk;
            if (id <= 255)
                fn_8013AA24(p, id, chunk.data, chunk.size);
            else
                ((Obj_8013AA24*)p)->v3(id, chunk.data, chunk.size);
            data = chunk.end;
        }
        break;
    }
    }
}

extern "C" void fn_8013AA24(u8* p, int cmd, u8* data, u32 size) {
    switch (cmd) {
    case 1: {
        u32 word = *(u32*)data;
        switch ((u8)(word >> 16)) {
        case 1: *(u16*)(p + 0x1c) |= (u16)word; break;
        case 2: *(u16*)(p + 0x1c) &= (u16)word; break;
        case 3: *(u16*)(p + 0x1c) ^= (u16)word; break;
        }
        break;
    }
    case 2: *(u32*)(p + 0x2c) = *(u32*)data; break;
    case 3: *(u32*)(p + 0x28) = *(u32*)(p + 0x24) + *(u32*)data; break;
    case 0x80:
        ((Obj_8013AA24*)p)->data(0, 0, data, size);
        break;
    case 0x81: {
        u32 len = *(u16*)(data + 2);
        u32 offset = (len + 3) & ~3;
        offset += 4;
        u8* next = data + offset;
        ((Obj_8013AA24*)p)->data(data + 4, len, next, size - (next - data));
        break;
    }
    case 0x82: break;
    }
}

#pragma use_lmw_stmw off
extern "C" u8 fn_8013AE14(void* param_1, u32 param_2)
{
    *(u32*)((u8*)param_1 + 0x54) = *(u32*)((u8*)param_1 + 0x40);
    u8 result = fn_8013A634((Obj_8013AA24*)((u8*)param_1 + 0x20), param_2);
    u32 andMask = 0xf;
    u32 orMask = 0;
    Iter_8013A388 end;
    end.node = (u8*)param_1 + 0x14;
    Iter_8013A388 b0;
    b0.node = *(void**)((u8*)param_1 + 0x14);
    Iter_8013A388 last = iterCopy_8013A388(iterCopy_8013A388(end));
    Iter_8013A388 cur = iterCopy_8013A388(iterCopy_8013A388(b0));
    Iter_8013A388* pcur = &cur;
    Iter_8013A388* plast = &last;
    while (iterNe2_8013A388(iterCopy_8013A388(*pcur), iterCopy_8013A388(*plast))) {
        u8* node = (u8*)pcur->node;
        pcur->node = *(void**)node;
        u8* obj = node - 0xc;
        u8 r = 0;
        if (fn_8013A634((Obj_8013AA24*)obj, param_2) || result) {
            r = 1;
        }
        result = r;
        andMask &= *(u32*)(obj + 0x30);
        orMask |= *(u32*)(obj + 0x30);
    }
    *(u32*)((u8*)param_1 + 0x1c) = andMask | (orMask << 16);
    return result;
}
#pragma use_lmw_stmw reset
extern char lbl_802911A0[];
extern char lbl_80292F24[];
extern void* lbl_80292F5C[];
extern "C" void* fn_8013AF0C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80292F5C;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_8013AF54()
{
	return 0;
}

extern "C" void fn_8013AF5C(void* param_1, fn_80139DB0_Obj* param_2) {
    if (param_2 != nullptr) {
        param_2->fn_0(1);
    }
}

extern "C" void fn_8013AF98(void** param_1, u32 param_2) {
    void* base = (void*)lbl_802911A0;
    *param_1 = base;
    *param_1 = (void*)lbl_80292F24;
    param_1[1] = (void*)param_2;
}

extern "C" void fn_80167880(void*, int);
extern char lbl_80292F24[];
extern "C" void* fn_8013AFB8(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80292F24;
        fn_80167880(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" char lbl_80301890[4];
typedef BOOL (*fn_8013B018_cb)(void*, u8**, u32);
extern "C" BOOL fn_8013B018(Parser_8013B018* obj, u8** param_2, u32* param_3, u32 param_4) {
    u8* p = *param_2;
    *param_2 = p + 0x20;
    *param_3 = *(u32*)(p + 0xc);
    if (fn_801E3C54(p, lbl_80301890, 4) != 0) {
        return FALSE;
    }
    if (*(u16*)(p + 4) != 0xFEFF) {
        return FALSE;
    }
    u16 ver = *(u16*)(p + 6);
    if (ver < 1) {
        return FALSE;
    }
    if ((u16)(ver + 0) > 3) {
        return FALSE;
    }
    return obj->parse(&p, param_4);
}

extern "C" void fn_8013B0E4(VObj_8013B140* self, u32** pp, u32* out, void* arg)
{
    u32* p = *pp;
    *pp = (u32*)((u8*)p + *p);
    *out = *p;
    self->v5(&p, arg);
}

extern "C" BOOL fn_8013B138(void);
extern "C" BOOL fn_8013B138(void)
{
    return TRUE;
}

extern "C" void fn_8013B140(VObj_8013B140* self, u32* p)
{
    u32 v = *p;
    self->v6(&v);
}

extern "C" Object_8013B178* fn_8013AD80(void* control, const void* id, u32 idSize);
#pragma push
#pragma opt_propagation off
#pragma opt_lifetimes off
extern "C" BOOL fn_8013B178(void* self, const ParseBlock_8013B178& block, u32 flags) {
    NodeIter_8013B178 fn_80167A18(void*, NodeIter_8013B178, void*);
    const Block_8013B178* raw = block.raw;
    u8* control = *(u8**)((u8*)self + 4);
    if (raw->type == 0xFFFFFFFF) {
        ((Object_8013B178*)(control + 0x20))->setSequence(raw->getContent());
        return TRUE;
    }
    if (flags & 0x10) {
        Object_8013B178* found = fn_8013AD80(control, raw->id, raw->idSize);
        if (found != NULL) {
            const Block_8013B178* current = block.raw;
            u32 size = ((current->idSize + 3) & ~3) + 0xc;
            found->setSequence((const u8*)current + size);
            return TRUE;
        }
    }
    if (flags & 0x20) {
        return TRUE;
    }
    Factory_8013B178* factory = *(Factory_8013B178**)(control + 0xc);
    if (factory == NULL) {
        return FALSE;
    }
    Object_8013B178* object = factory->create((const Block_8013B178**)&block);
    if (object == NULL) {
        return (flags >> 6) & 1;
    }
    object->control = control;
    NodeIter_8013B178 result = listInsert_8013B178((List_8013B178*)(control + 0x10),
                                                   ((List_8013B178*)(control + 0x10))->end(), (u8*)object + 0xc);
    return TRUE;
}
#pragma pop
extern "C" void fn_8013B368(u32** src, u8* dst)
{
    u32* p = *src;
    u32 hdr;
    u32 size;
    u8 type;
    *(u32*)(dst + 8) = 0;
    *(u32*)(dst + 0xc) = 0;
    hdr = *p;
    type = hdr >> 24;
    size = hdr & 0xffffff;
    dst[0] = type;
    *(u32*)(dst + 4) = size;
    if (type != 0) {
        u8* data = (u8*)(p + 1);
        if (type <= 0x7f) {
            *(u8**)(dst + 0xc) = data;
        } else {
            *(u8**)(dst + 8) = data;
            *(u8**)(dst + 0xc) = data + size;
        }
    }
}

extern "C" void fn_8013B3B4(u32** src, Chunk_8013B368* dst)
{
    u32 size;
    u32* s = *src;
    u8* p = (u8*)fn_80167818(s, &size, dst, 0);
    dst->size = size;
    if (size == 0) {
        dst->data = 0;
        dst->end = p;
    } else {
        dst->data = p;
        dst->end = p + ((size + 3) & ~3);
    }
}

extern "C" void fn_80132C50(void*, int);
extern char lbl_8029308C[];
extern "C" void* fn_8013B42C(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_8029308C;
        fn_80132C50(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern "C" void* fn_8013B620(void*, void*, void*);
extern "C" void* fn_8013B6EC(void*, void*, void*);
extern "C" void* fn_8013B7B8(void*, void*, void*);
extern "C" void* fn_8013B884(void*, void*, void*);
extern "C" void* fn_8013B950(void*, void*, void*);
extern "C" int fn_8013B48C(u8* self, void** __restrict out, u8** __restrict data) {
    void* (*create)(void*, void*, void*);
    int type;
    void* object;
    *out = 0;
    u8* block = *data;
    switch (*(s32*)(block + 4)) {
    case 'JACT':
        type = 2;
        create = fn_8013B620;
        break;
    case 'JCMR':
        type = 3;
        create = fn_8013B6EC;
        break;
    case 'JABL':
        type = 4;
        create = fn_8013B7B8;
        break;
    case 'JLIT':
        type = 5;
        create = fn_8013B884;
        break;
    case 'JFOG':
        type = 6;
        create = fn_8013B950;
        break;
    default:
        return 0;
    }
    System_8013B48C* system = *(System_8013B48C**)(self + 0xc);
    switch (system->findObject(&object, block + 12, type)) {
    case 0:
        *out = create(data, object, *(void**)(self + 0xc));
        return 1;
    case 2:
        return 1;
    case 1:
    default:
        return 0;
    }
}

extern "C" void* fn_8015A90C(s32 size);
extern "C" void* fn_8013BDE8(void* p, void* a, void* b);
extern "C" void* fn_80133C68(void* p, void* a, void* b);
extern "C" void* fn_8013B620(void* param_1, void* param_2, void* param_3) {
    void* r31;
    void* r30;
    r31 = fn_8015A90C(0x14c);
    if (r31 != 0) {
        r31 = fn_8013BDE8(r31, param_3, param_2);
    }
    if (r31 == 0) {
        return 0;
    }
    r30 = fn_8015A90C(0x38);
    if (r30 != 0) {
        r30 = fn_80133C68(r30, param_1, r31);
    }
    if (r30 == 0) {
        r30 = 0;
    } else {
        VObj_8013B620* obj = *(VObj_8013B620**)((u8*)r30 + 0x34);
        if (obj != 0) {
            obj->v1(r30);
        }
    }
    return r30;
}

extern "C" void* fn_8013D098(void* param_1, void* param_2, void* param_3);
extern "C" void* fn_80134440(void* param_1, void* param_2, void* param_3);
extern "C" void* fn_8013B6EC(void* param_1, void* param_2, void* param_3) {
    void* obj;
    void* result;
    obj = fn_8015A90C(0x120);
    if (obj != 0) {
        obj = fn_8013D098(obj, param_3, param_2);
    }
    if (obj == 0) {
        return 0;
    }
    result = fn_8015A90C(0x38);
    if (result != 0) {
        result = fn_80134440(result, param_1, obj);
    }
    if (result == 0) {
        result = 0;
    } else {
        VObj_8013B6EC* v = *(VObj_8013B6EC**)((u8*)result + 0x34);
        if (v != 0) {
            v->v1(result);
        }
    }
    return result;
}

extern "C" void* fn_8013CDFC(void* p, void* a, void* b);
extern "C" void* fn_801341A8(void* p, void* a, void* b);
extern "C" void* fn_8013B7B8(void* param_1, void* param_2, void* param_3) {
    void* obj = fn_8015A90C(0x64);
    if (obj != 0) {
        obj = fn_8013CDFC(obj, param_3, param_2);
    }
    if (obj == 0) {
        return 0;
    }
    void* result = fn_8015A90C(0x38);
    if (result != 0) {
        result = fn_801341A8(result, param_1, obj);
    }
    if (result == 0) {
        result = 0;
    } else {
        VObj_8013B7B8* v = *(VObj_8013B7B8**)((u8*)result + 0x34);
        if (v != 0) {
            v->v1(result);
        }
    }
    return result;
}

extern "C" void* fn_8013E3A4(void* self, void* a, void* b);
extern "C" void* fn_80134B98(void* p, void* a, void* b);
extern "C" void* fn_8013B884(void* p1, void* p2, void* p3) {
    void* r31;
    void* r30;
    void* vt;
    r31 = fn_8015A90C(0x11c);
    if (r31 != 0) {
        r31 = fn_8013E3A4(r31, p3, p2);
    }
    if (r31 == 0) {
        return 0;
    }
    r30 = fn_8015A90C(0x38);
    if (r30 != 0) {
        r30 = fn_80134B98(r30, p1, r31);
    }
    if (r30 == 0) {
        return 0;
    }
    vt = *(void**)((u8*)r30 + 0x34);
    if (vt != 0) {
        ((VObj_8013B620*)vt)->v1(r30);
    }
    return r30;
}

extern "C" void* fn_8013DDA4(void* p, void* a, void* b);
extern "C" void* fn_801348F4(void* p, void* a, void* b);
extern "C" void* fn_8013B950(void* param_1, void* param_2, void* param_3) {
    void* r31;
    void* r30;
    void* r29;
    void* r28;
    r28 = param_1;
    r29 = param_3;
    r30 = param_2;
    r31 = fn_8015A90C(0x8c);
    if (r31 != 0) {
        r31 = fn_8013DDA4(r31, r29, r30);
    }
    if (r31 == 0) {
        return 0;
    }
    r30 = fn_8015A90C(0x38);
    if (r30 != 0) {
        r30 = fn_801348F4(r30, r28, r31);
    }
    if (r30 == 0) {
        r30 = 0;
    } else {
        void* obj = *(void**)((u8*)r30 + 0x34);
        if (obj != 0) {
            ((void (*)(void*, void*))(*(void***)obj)[3])(obj, r30);
        }
    }
    return r30;
}

extern "C" s32 fn_8013BA1C(void* a, u8* b, VObj_8013BA1C* c, u32 d) {
    u8 out[48];
    u8 tmp[48];
    if (c == nullptr) {
        return 0;
    }
    if (!c->v12(d, out)) {
        return 0;
    }
    fn_80133000(tmp, b + 0x18, b + 0xc, b);
    fn_801C5DA8(out, tmp, a);
    return 1;
}

extern "C" void fn_801C61AC(void* p, f32 x, f32 y, f32 z);
extern "C" void fn_801C5DA8(void* a, void* b, void* c);
extern "C" void fn_801C5E74(void* a, void* b);
extern "C" void fn_80133000(void* a, void* b, void* c, void* d);
extern "C" void fn_801C5DA8(void*, void*, void*);
extern "C" void fn_801C5E74(void*, void*);
extern "C" void fn_801C61AC(void*, f32, f32, f32);
extern "C" s32 fn_8013BAB4(void* a, f32* b, VObj_8013BA1C* c, u32 d) {
    u8 out[48];
    u8 pos[48];
    if (c == nullptr) {
        return 0;
    }
    if (!c->v12(d, out)) {
        return 0;
    }
    fn_801C61AC(pos, b[0], b[1], b[2]);
    fn_801C5DA8(out, pos, a);
    return 1;
}

#pragma dont_inline on
extern "C" s32 fn_8013BB4C(void* a, u8* b, VObj_8013BA1C* c, u32 d) {
    u8 out[48];
    u8 tmp[48];
    u8 pos[48];
    if (c == nullptr) {
        return 0;
    }
    if (!c->v12(d, out)) {
        return 0;
    }
    fn_80133000(tmp, b + 0x18, b + 0xc, b);
    fn_801C5E74(out, pos);
    fn_801C5DA8(pos, tmp, a);
    return 1;
}
#pragma dont_inline reset

extern "C" s32 fn_8013BBF0(void* a, f32* b, void* c, u32 d) {
    u8 out[48];
    u8 tmp[48];
    u8 pos[48];
    if (c == nullptr) {
        return 0;
    }
    if (!((u8 (*)(void*, u32, void*))(*(void***)c)[14])(c, d, out)) {
        return 0;
    }
    fn_801C61AC(tmp, b[0], b[1], b[2]);
    fn_801C5E74(out, pos);
    fn_801C5DA8(pos, tmp, a);
    return 1;
}

#pragma dont_inline on
extern "C" void fn_8013BC94(void* a, void* b, void* c, void* d, void* e) {
    ((VObj_8013BC94*)a)->v7(c == NULL ? -1 : *(u32*)b, d, e);
}
#pragma dont_inline reset

#pragma dont_inline on
extern "C" u32 fn_8013BCDC(NaviTracker* param_1, u32 param_2) {
    u32 out;
    if (param_1->fn_13(&out, param_2, 0) != 0) {
        return 0;
    }
    return out;
}

extern void* lbl_8029260C[];
extern void* lbl_8029259C[];
extern "C" void fn_8013CD54(void);
extern "C" void fn_801E0DB8(void* p, void* f, u32 a, u32 b, u32 c);
extern "C" void* fn_8013BDE8(void* param_1, void* param_2, void* param_3) {
    u32* self = (u32*)param_1;
    u8* sub = (u8*)param_1 + 0xc;
    *(void**)param_1 = lbl_8029260C;
    self[1] = (u32)sub;
    self[2] = 0xe;
    *(void**)param_1 = lbl_8029259C;
    fn_801E0DB8(sub, fn_8013CD54, 0, 0x14, 0xe);
    *(void**)param_1 = lbl_8029320C;
    self[0x49] = (u32)param_2;
    self[0x4a] = (u32)param_3;
    self[0x4b] = 0;
    self[0x4c] = 0;
    self[0x4d] = 0;
    self[0x4e] = 0;
    self[0x4f] = -1;
    *(u8*)(self + 0x50) = 0;
    self[0x51] = 0;
    self[0x52] = -1;
    return param_1;
}

#pragma dont_inline reset

extern void* lbl_8029320C[];
extern "C" void* fn_80133C0C(void* ptr, s16 param_2);
extern "C" void* fn_8013BEB0(void* ptr, s16 param_2) {
    if (ptr) {
        *(void**)ptr = lbl_8029320C;
        ((NaviTracker*)ptr)->fn_3(0);
        fn_80133C0C(ptr, 0);
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_8013C6BC(void*, void*);
extern "C" void fn_8013345C(void);
extern u8 lbl_802C6690[];
extern u8 lbl_802C66F4[];
extern "C" void fn_8013BFB4(void* param_1, void* param_2) {
    struct VObj {
        virtual void vf0();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual u32 vf4();
        virtual void vf5(u32);
    };
    struct Entry1 {
        s32 unk0;
        s32 id;
        u8 pad[0xc];
        f32 (VObj::*fn)();
    };
    struct Entry2 {
        s32 unk0;
        s32 id;
        u8 pad0[0x10];
        f32 (VObj::*fn)();
        u8 pad1[0xc];
    };
    struct Slot {
        u8 pad[4];
        s32 unk4;
        void* func;
        f32 value;
    };
    VObj* o = *(VObj**)((u8*)param_1 + 0x128);
    o->vf5(o->vf4() | 1);
    fn_8013C6BC(param_1, *(void**)((u8*)param_2 + 0x14));
    for (Entry1* e = (Entry1*)lbl_802C6690; e->id != -1; e++) {
        f32 val = ((*(VObj**)((u8*)param_1 + 0x128))->*(e->fn))();
        Slot* s = (Slot*)((u8*)*(void**)((u8*)param_1 + 4) + e->id * 0x14);
        s->func = (void*)fn_8013345C;
        s->unk4 = 0;
        s->value = val;
    }
    for (Entry2* e2 = (Entry2*)lbl_802C66F4; e2->id != -1; e2++) {
        f32 val = ((*(VObj**)((u8*)param_1 + 0x128))->*(e2->fn))();
        Slot* s = (Slot*)((u8*)*(void**)((u8*)param_1 + 4) + e2->id * 0x14);
        s->func = (void*)fn_8013345C;
        s->unk4 = 0;
        s->value = val;
    }
}

extern "C" void fn_8013C0E4(void* param_1) {
    NaviTracker* piVar1 = *(NaviTracker**)((u8*)param_1 + 0x128);
    piVar1->fn_5(piVar1->fn_4() & 0xfffffffe);
}

extern "C" void fn_8013C138(void* param_1, void* param_2) {
    fn_8013C544(param_1, *(void**)((u8*)param_2 + 0x14));
    void* obj = *(void**)((u8*)param_1 + 0x128);
    ((void (*)(void*))(*(void***)obj)[5])(obj);
}

extern "C" void fn_8013C17C(void* param_1, void* param_2, void* param_3, void* param_4, void* param_5, void* param_6) {
    fn_8013BC94(*(void**)((u8*)param_1 + 0x128), param_3, param_4, param_5, param_6);
}

extern void* lbl_802930A0[];
extern "C" void fn_8013C508(void* a, void* b, void* c, void* d, void* e);
extern "C" void fn_8013BC94(void* a, void* b, void* c, void* d, void* e);
extern "C" void fn_8013C544(void* a, void* b);
extern "C" void fn_8013C1B0(void* param_1, void* param_2, void* param_3, void* param_4) {
    void* local[3];
    local[0] = lbl_802930A0[0];
    local[1] = lbl_802930A0[1];
    local[2] = lbl_802930A0[2];
    fn_8013C508(param_1, local, param_2, param_3, param_4);
}

extern void* lbl_802930AC[];
extern "C" void fn_8013C204(void* param_1, void* param_2, void* param_3, void* param_4) {
    void* local[3];
    local[0] = lbl_802930AC[0];
    local[1] = lbl_802930AC[1];
    local[2] = lbl_802930AC[2];
    fn_8013C508(param_1, local, param_2, param_3, param_4);
}

extern "C" void fn_8013C258(void* param_1, s32 param_2, void** param_3) {
    if (param_2 != 2) {
        return;
    }
    *(void**)((u8*)param_1 + 0x12c) = *param_3;
}

extern void* lbl_802930B8[];
extern "C" void fn_8013C26C(void* param_1, void* param_2, void* param_3, void* param_4) {
    void* local[3];
    local[0] = lbl_802930B8[0];
    local[1] = lbl_802930B8[1];
    local[2] = lbl_802930B8[2];
    fn_8013C508(param_1, local, param_2, param_3, param_4);
}

extern "C" void fn_8013C2C0(void* param_1, s32 param_2, void** param_3) {
    if (param_2 != 2) {
        return;
    }
    *(void**)((u8*)param_1 + 0x130) = *param_3;
}

extern "C" void fn_8013C2D4(void* param_1, s32 param_2, u32 param_3) {
    switch (param_2) {
    case 0x18:
        *(u32*)((u8*)param_1 + 0x138) = fn_8013BCDC((NaviTracker*)*(void**)((u8*)param_1 + 0x124), param_3);
        break;
    }
}

extern "C" void fn_8013C318(void* param_1, s32 param_2, u32* param_3) {
    switch (param_2) {
    case 0x18:
        *(u32*)((u8*)param_1 + 0x13c) = fn_8013BD28(*(void**)((u8*)param_1 + 0x138), param_3);
        break;
    case 0x19:
        *(u32*)((u8*)param_1 + 0x13c) = *param_3;
        break;
    }
}

extern "C" void fn_8013C374(void* param_1, s32 param_2, u32* param_3) {
    switch (param_2) {
    case 2: {
        u8 b = (u8)((0 - *param_3 | *param_3) >> 31);
        if (*(u8*)((u8*)param_1 + 0x140) != b) {
            *(u8*)((u8*)param_1 + 0x140) = b;
            switch (*(s32*)((u8*)param_1 + 0x134)) {
            case 1: {
                u32 a = 0;
                s32 c = -1;
                if (b != 0) {
                    a = *(u32*)((u8*)param_1 + 0x138);
                    c = *(s32*)((u8*)param_1 + 0x13c);
                }
                (*(VObj_8013C374**)((u8*)param_1 + 0x128))->v9(a, c);
                break;
            }
            case 0:
                break;
            }
        }
        break;
    }
    }
}

extern "C" void fn_8013C3FC(void* param_1, s32 param_2, void** param_3) {
    if (param_2 != 2) {
        return;
    }
    *(void**)((u8*)param_1 + 0x134) = *param_3;
}

extern "C" void fn_8013C410(void* param_1, s32 param_2, u32 param_3) {
    switch (param_2) {
    case 0x18:
        *(u32*)((u8*)param_1 + 0x144) = fn_8013BCDC((NaviTracker*)*(void**)((u8*)param_1 + 0x124), param_3);
        break;
    }
}

extern "C" void fn_8013C454(void* param_1, s32 param_2, u32* param_3) {
    switch (param_2) {
    case 0x18:
        *(u32*)((u8*)param_1 + 0x148) = fn_8013BD28(*(void**)((u8*)param_1 + 0x138), param_3);
        break;
    case 0x19:
        *(u32*)((u8*)param_1 + 0x148) = *param_3;
        break;
    }
}

extern "C" void fn_8013C4B0(void* param_1, s32 param_2, u32* param_3) {
    switch (param_2) {
    case 2:
        (*(VObj_8013C4B0**)((u8*)param_1 + 0x128))->v10(*param_3 != 0, *(u32*)((u8*)param_1 + 0x144), *(u32*)((u8*)param_1 + 0x148));
        break;
    }
}

extern "C" void fn_8013C508(void* a, void* b, void* c, void* d, void* e) {
    switch ((s32)c) {
    case 0x19:
        fn_801E10DC(*(void**)((u8*)a + 0x128), *(int*)d, c, (int)d);
        break;
    }
}

extern u8 lbl_80201E50[];
extern u8 lbl_80201E5C[];
extern u8 lbl_80201E68[];
extern "C" void fn_80133694(void*, f32*, const void*);
extern "C" void PSMTXMultVec(void*, f32*, f32*);
extern "C" void fn_801331C0(f32*, f32*, f32*, f32*);
#pragma push
#pragma dont_inline on
extern "C" void fn_8013C544(void* param_1, void* param_2) {
    u8* other = (u8*)param_2;
    u8* self = (u8*)param_1;
    f32 pos[9];
    f32 v[9];
    f32 m[12];
    f32* p;
    f32* q;
    u8 ok;
    fn_80133694(self, pos, lbl_80201E50);
    fn_80133694(self, pos + 3, lbl_80201E5C);
    fn_80133694(self, pos + 6, lbl_80201E68);
    if (self[0x140] == 0) {
        if (other[0x74] == 0) {
            q = pos;
        } else {
            PSMTXMultVec(other + 0x98, pos, v);
            f32 y = pos[4] + *(f32*)(other + 0x90);
            v[3] = pos[3];
            v[4] = y;
            v[5] = pos[5];
            q = v;
        }
        p = q;
    } else {
        p = pos;
        switch (*(s32*)(self + 0x134)) {
        case 0:
            if (!(u8)fn_8013BA1C(m, (u8*)p, *(VObj_8013BA1C**)(self + 0x138), *(u32*)(self + 0x13c))) {
                ok = 0;
            } else {
                fn_801331C0(v + 6, v + 3, v, m);
                ok = 1;
            }
            if (!ok) {
                return;
            }
            p = v;
            break;
        case 1:
            break;
        }
    }
    struct Pane {
        virtual void vf8(f32*);
        virtual void vfc(f32*);
        virtual void vf10(f32*);
        virtual void vf14(f32*);
        virtual void vf18(f32*);
        virtual void vf1c(f32*);
        virtual void vf20(f32*);
        virtual void vf24(f32*);
        virtual void vf28(f32*);
        virtual void vf2c(f32*);
        virtual void vf30(f32*);
        virtual void vf34(f32*);
        virtual void vf38(f32*);
        virtual void vf3c(f32*);
        virtual void vf40(f32*);
        virtual void vf44(f32*);
        virtual void vf48(f32*);
        virtual void vf4c(f32*);
        virtual void vf50(f32*);
    };
    (*(Pane**)(self + 0x128))->vf40(p);
    (*(Pane**)(self + 0x128))->vf50(p + 3);
    (*(Pane**)(self + 0x128))->vf48(p + 6);
}

extern "C" void fn_80133624(void*, const void*, f32*);
#pragma push
#pragma dont_inline off
extern "C" void fn_8013C6BC(void* param_1, void* param_2) {
    struct Actor {
        virtual void vf08();
        virtual void vf0c();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1c();
        virtual void vf20();
        virtual void vf24();
        virtual void vf28();
        virtual void vf2c();
        virtual void vf30();
        virtual void vf34();
        virtual void vf38();
        virtual void vf3c(f32*);
        virtual void vf40();
        virtual void vf44(f32*);
        virtual void vf48();
        virtual void vf4c(f32*);
    };
    struct Vec3 {
        f32 x, y, z;
        void set(f32 b, f32 a, const f32& c) { y = b; x = a; z = c; }
    };
    f32 pos[9];
    f32 v[9];
    f32 m[12];
    f32* p;
    f32* q;
    u8 ok;

    (*(Actor**)((u8*)param_1 + 0x128))->vf3c(pos);
    (*(Actor**)((u8*)param_1 + 0x128))->vf4c(pos + 3);
    (*(Actor**)((u8*)param_1 + 0x128))->vf44(pos + 6);
    if (*(u8*)((u8*)param_1 + 0x140) == 0) {
        if (*(u8*)((u8*)param_2 + 0x75) == 0) {
            q = pos;
        } else {
            PSMTXMultVec((u8*)param_2 + 0xc8, pos, v);
            ((Vec3*)(v + 3))->set(pos[4] + *(f32*)((u8*)param_2 + 0x94), pos[3], pos[5]);
            q = v;
        }
        p = q;
    } else {
        p = pos;
        switch (*(s32*)((u8*)param_1 + 0x134)) {
        case 0:
            if (!(u8)fn_8013BB4C(m, (u8*)p, *(VObj_8013BA1C**)((u8*)param_1 + 0x138), *(u32*)((u8*)param_1 + 0x13c))) {
                ok = 0;
            } else {
                fn_801331C0(v + 6, v + 3, v, m);
                ok = 1;
            }
            if (!ok) {
                return;
            }
            p = v;
            break;
        case 1:
            break;
        }
    }
    fn_80133624(param_1, lbl_80201E50, p);
    fn_80133624(param_1, lbl_80201E5C, p + 3);
    fn_80133624(param_1, lbl_80201E68, p + 6);
}
#pragma pop

#pragma pop
extern "C" u32 fn_80136314(u32 i);
#pragma dont_inline on
extern "C" void fn_8013C838(void* a, void* b, f32 x) {
    PmfObj_8013C838* obj = *(PmfObj_8013C838**)((u8*)b + 0x128);
    f32 t;
    f32 s = x;
    s32 off = *(s32*)((u8*)a + 8);
    u8* q = (u8*)b + off;
    s32 w = *(s32*)(q - 1);
    u8 k = w;
    t = (obj->*(*(PmfFunc_8013C838*)((u8*)a + 0x24)))(q, x);
    switch ((w >> 8) & 0xff) {
    case 1:
        s = t - s;
        break;
    }
    if (t > lbl_80301898) {
        s = ((f64 (*)(f32, f32))fn_80136314(k))(s, t);
    }
    (obj->*(*(PmfFunc2_8013C838*)((u8*)a + 0xc)))(s);
}
#pragma dont_inline reset
extern "C" void fn_80133414(void*, int);
extern char lbl_80293190[];
extern "C" void* fn_8013C91C(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80293190;
        fn_80133414(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}