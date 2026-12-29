#include "types.h"
#include "sdk/Dolphin/vec.h"
#include "Navi/d_resorce.h"
extern u8 g_mDoMtx_stack_now[];
extern u8 lbl_8029B5D0[];
extern u8 lbl_8027F308[];
extern "C" void fn_801AE124(void* p);
extern void* lbl_801F9650[];
extern "C" void fn_801C61AC(void* p, f32 x, f32 y, f32 z);
extern "C" void fn_8000C950(void* m, s32 a, s32 b, s32 c);
extern "C" void fn_801C5D74(void* p, void* q);
extern "C" int fn_800183AC(void* p, void* f, void* a);
extern "C" int fn_800175B8(void* p);
extern "C" int fn_80064430(u8* p);
extern u8 g_j3dSys[];
extern "C" void fn_80041268(void* a, u8* b, int n);
extern "C" void fn_8000EB8C(void* a, void* b, f32 c);
extern "C" void fn_8000EBB8(void* a);
extern void* lbl_8027F2C0[];

extern void* lbl_8027F2C0[];

extern void* lbl_8027F240[];
extern void* lbl_8027F214[];

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80061948-0x8006cfd8 (186 functions). split_file divides it into the game's real files.

extern void* lbl_8027F1FC[];
extern char lbl_8027F098[];
extern void* lbl_80247430[];
extern void* lbl_802474F4[];
extern "C" f32 fn_80116064(f32 x);
extern "C" void* fn_8004F19C(void* ptr, s16 param_2);
extern "C" void fn_801E0DB8(void* arr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void fn_80067EEC(void* p);
extern "C" int strcmp(const char* a, const char* b);
extern "C" void OSReport_Error(const char* fmt, ...);
extern "C" int fn_80062FE4(void* p);
extern "C" f32 fn_801AB758(f32);
extern "C" void fn_801ACC40(void*, u32, void*);
extern "C" void* fn_800637F0(void* a, u8* p, int n);
extern "C" int fn_8006387C(void* param_1, int param_2);
extern "C" void fn_8000FA24(void* p);
extern "C" void fn_801E4250(char* buf, u32 n, const char* fmt, ...); // snprintf
extern "C" void* mDoDvdThd_mountArchive_create(const char* path, u8 mountDirection, u32 heap);
extern "C" char* strncpy(char* dst, const char* src, u32 n);
extern char lbl_8027EDB0[]; // this file's strings
extern "C" void* fn_8000F484(void);
extern "C" void* fn_8000F74C(u32 size, void* parent, u32 align);
extern "C" void* fn_8000F894(u32 size, u32 align);
extern "C" u32 fn_8000F9E8(void* heap);
extern "C" void fn_8000FAB4(void);
extern "C" u32 fn_80159DB4(void* heap, void* block);
extern "C" void DCFlushRangeNoSync(void* start, u32 size);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void* a, const char* file, s32 line, const char* fmt, ...);
extern "C" int fn_80061D84(void* info);
extern char lbl_802FC7B8[4];
extern char lbl_802FC7BC[4];
extern volatile s32 lbl_802FF158;
extern s8 lbl_802FF15C;
extern volatile s32 lbl_802FF160;
extern s8 lbl_802FF164;
extern "C" void fn_8015AB1C(void* ptr);
extern "C" int fn_800636F4(s32, void*, s32);
extern "C" void fn_8000DDAC(void*, void*, s32);
extern "C" void mDoExt_McaMorf_updateDL(void*);
extern "C" void fn_801AFE98(void*, void*);
extern "C" void fn_8000EBB8(void*);
extern "C" void dNpc_setAnm(void*, void*, s32, s32, f32, f32, f32, f32);
extern u8 lbl_802FF17C;
extern s32 lbl_802FF170;
extern s32 lbl_802FC910;
extern "C" void OSPanic(const char* file, int line, const char* fmt, ...);
extern "C" int fn_80068190(u8* p);
extern "C" int fn_801E2F8C(s32 v);
extern void* lbl_8024745C[];
extern u16 lbl_80280080[];
extern u16 lbl_802FC94C[4];
extern int lbl_802FC930;  // SDA label
extern void* lbl_802B7CA0[];  // Address table
extern void* lbl_802BB0FC[];
extern "C" int fn_8006A814(void* self, s32 mode);
extern "C" int fn_80010C6C(void* self, s32 a, s32 b, s32 c);
extern f32 lbl_80300418;
extern void* lbl_802BF814[];
extern f64 lbl_80300470;  // SDA label
extern "C" void fn_8002F358(int, int);
extern f32 lbl_80300468; // SDA label
extern f32 lbl_80300460; // SDA label
extern "C" int fn_80020EA4(void* a, void* b);
extern "C" int fn_8006A1D0(u8* p);
extern f32 lbl_80300448; // SDA label
extern f32 lbl_80300464; // SDA label
extern s32 lbl_802802A8[];
extern u8 lbl_80280248[];
extern f32 lbl_8030046C;  // SDA label
extern void* lbl_80280230[];
extern "C" void fn_8006C404(void* p);
extern "C" void fn_8006C5B0(s32, s32 = 0);
extern u32 lbl_802FC710;
extern "C" void fn_80030534(void*, int, int);
extern "C" void* fn_80022434(s32);
struct StateObj80066A80;
typedef void (StateObj80066A80::*StateFunc80066A80)(s32);
struct StateObj80066A80 {
    u8 pad[0x3ba];
    s8 m_3ba;
    u8 pad2[0x3c0 - 0x3bb];
    StateFunc80066A80 m_func;
};
extern StateFunc80066A80 lbl_8027FAC0;
struct StateObj8006792C;
typedef void (StateObj8006792C::*StateFunc8006792C)(s32);
struct StateObj8006792C {
    u8 pad[0x280];
    u16 m_280;
    s8 m_282;
    u8 pad2[0x284 - 0x283];
    StateFunc8006792C m_284;
    u8 pad3[0x296 - 0x290];
    u16 m_296;
};
extern StateFunc8006792C lbl_8027FC20;
extern "C" u16 fn_80067E94(u16* p);
struct StateObj8006A924;
typedef void (StateObj8006A924::*StateFunc8006A924)(s32);
struct StateObj8006A924 {
    u8 pad[0x27c];
    s8 m_27c;
    u8 pad2[0x280 - 0x27d];
    StateFunc8006A924 m_func;
};
extern StateFunc8006A924 lbl_802800FC;
struct StateObj80068338;
typedef void (StateObj80068338::*StateFunc80068338)(s32);
struct StateObj80068338 {
    u8 pad[0x28c];
    s8 m_state;
    u8 pad2[0x290 - 0x28d];
    StateFunc80068338 m_func;
};
extern StateFunc80068338 lbl_8027FD2C;
extern StateFunc80068338 lbl_8027FD38;
// Same steps as fn_80068338, for a caller that already holds the address of the state function.
static inline void changeAction80068338(StateObj80068338* self, StateFunc80068338* cur, StateFunc80068338 func) {
    if (*cur != func) {
        if (*cur) {
            self->m_state = -1;
            (self->**cur)(0);
        }
        *cur = func;
        self->m_state = 0;
        (self->**cur)(0);
    }
}
struct StateObj80069928;
typedef void (StateObj80069928::*StateFunc80069928)(s32);
struct StateObj80069928 {
    u8 pad[0x260];
    s8 m_state;
    u8 pad2[3];
    StateFunc80069928 m_func;
};
extern StateFunc80069928 lbl_8027FED0;
static inline void changeAction80069928(StateObj80069928* self, StateFunc80069928* cur, StateFunc80069928 func) {
    if (*cur != func) {
        if (*cur) {
            self->m_state = -1;
            (self->**cur)(0);
        }
        *cur = func;
        self->m_state = 0;
        (self->**cur)(0);
    }
}
extern "C" BOOL fn_80068338(StateObj80068338* self, StateFunc80068338* func, s32 arg);
static inline BOOL setAction80068338(u8* p, StateFunc80068338 func) {
    return fn_80068338((StateObj80068338*)p, &func, 0);
}
struct cXyz {
    f32 x;
    f32 y;
    f32 z;
    void operator=(const cXyz& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
};
extern cXyz lbl_802BEDF4; // cXyz::Zero
extern "C" void __register_global_object(void* object, void* destructor, void* regmem);
extern "C" void* fn_8000CEC4(void* ptr, s16 param_2); // cXyz::~cXyz
// cXyz with the inline copy constructor and destructor that the returned temporaries go through.
struct cXyzTmp {
    f32 x;
    f32 y;
    f32 z;
    cXyzTmp(const cXyzTmp& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    ~cXyzTmp() {}
};
extern "C" cXyz fn_8011586C(const void* a, const void* b);    // cXyz::operator+
extern "C" cXyzTmp fn_801158C0(const void* a, const void* b); // cXyz::operator-
extern u32 g_naviRuleFlags;
extern cXyz lbl_802C2DCC; // fn_8006A490's static scale, its destructor chain link and its guard
extern u8 lbl_802C2DC0[];
extern s8 lbl_802FF17D;
extern "C" cXyz fn_8008DAA0(void);
extern void* g_dPa_control;
extern "C" void* dPa_control_set(void* control, u8 groupId, u16 userId, void* pos, void* angle, void* scale, u8 alpha, void* callback, s32 a, s32 b, s32 c);
struct VObj800636F4_10 { u8 pad[0x10]; virtual void Destroy(int); };
struct VObj800636F4_14 { virtual void f0(); virtual void Release(); };
extern "C" void fn_80061948(void* param_1) {
    *(u16*)((u8*)param_1 + 0xe) = 0;
    *(u32*)((u8*)param_1 + 0x10) = 0;
    *(u32*)((u8*)param_1 + 0x14) = 0;
    *(u32*)((u8*)param_1 + 0x18) = 0;
    *(u32*)((u8*)param_1 + 0x1c) = 0;
    *(u32*)((u8*)param_1 + 0x20) = 0;
}

extern "C" void fn_8000FA24(void* p);
extern "C" u8* fn_80061968(u8* p, s16 n) {
    u8* obj;

    if (p != 0) {
        obj = *(u8**)(p + 0x10);
        if (obj != 0) {
            (*(void (**)(u8*, s32))(*(u8**)(obj + 0x10) + 8))(obj, 1);
            *(u32*)(p + 0x10) = 0;
        } else if (*(u32*)(p + 0x14) != 0) {
            if (*(void**)(p + 0x1c) != 0) {
                fn_8000FA24(*(void**)(p + 0x1c));
                *(u32*)(p + 0x1c) = 0;
            }
            if (*(u32*)(p + 0x20) != 0) {
                *(u32*)(p + 0x20) = 0;
            }
            (*(void (**)(u8*))(**(u8***)(p + 0x14) + 0xc))(*(u8**)(p + 0x14));
            *(u32*)(p + 0x14) = 0;
        }
        if (n > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

struct NaviTevBlock {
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
    virtual void load();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual u8* getStage(int);
};

static inline void NaviCopyTexture(u8* tex, u16 i, u8* src) {
    u8* dst = *(u8**)(tex + 4) + i * 0x20;

    dst[0x0] = src[0x0];
    dst[0x1] = src[0x1];
    *(u16*)(dst + 0x2) = *(u16*)(src + 0x2);
    *(u16*)(dst + 0x4) = *(u16*)(src + 0x4);
    dst[0x6] = src[0x6];
    dst[0x7] = src[0x7];
    dst[0x8] = src[0x8];
    dst[0x9] = src[0x9];
    *(u16*)(dst + 0xa) = *(u16*)(src + 0xa);
    *(u32*)(dst + 0xc) = *(u32*)(src + 0xc);
    dst[0x10] = src[0x10];
    dst[0x11] = src[0x11];
    dst[0x12] = src[0x12];
    dst[0x13] = src[0x13];
    dst[0x14] = src[0x14];
    dst[0x15] = src[0x15];
    dst[0x16] = src[0x16];
    dst[0x17] = src[0x17];
    dst[0x18] = src[0x18];
    dst[0x19] = src[0x19];
    *(s16*)(dst + 0x1a) = *(s16*)(src + 0x1a);
    *(u32*)(dst + 0x1c) = *(u32*)(src + 0x1c);
    dst = *(u8**)(tex + 4) + i * 0x20;
    *(u32*)(dst + 0x1c) = src + *(u32*)(dst + 0x1c) - dst;
    dst = *(u8**)(tex + 4) + i * 0x20;
    *(u32*)(dst + 0xc) = src + *(u32*)(dst + 0xc) - dst;
}
extern "C" char* fn_801194B4(void*, u16);
extern "C" int OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(int);
extern "C" void GDInitGDLObj(void*, void*, u32);
extern u8 lbl_802EE618[];
extern void* __GDCurrentDL;
extern u8* lbl_802FF138;
extern u8* lbl_802FF13C;
extern u8 g_j3dSys[ ];
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80061A38(u8* p) {
    u8* tex = *(u8**)(p + 0x6c);
    if (!tex) return;
    void* names = *(void**)(p + 0x70);
    if (!names) return;
    for (u16 i = 0; i < *(u16*)tex; i++) {
        char* name = fn_801194B4(names, i);
        if ((u8)name[0] == 'Z') {
            if (name[1] == 'A') {
                NaviCopyTexture(tex, i, lbl_802FF138);
            } else if (name[1] == 'B') {
                NaviCopyTexture(tex, i, lbl_802FF13C);
            }
        }
    }
    *(void**)(g_j3dSys + 0x58) = tex;
    u8* mat;
    NaviTevBlock* block;
    int update;
    update = *(int*)(p + 0x1c) == 1;
    for (u16 i = 0; i < *(u16*)(p + 0x5c); i++) {
        mat = (*(u8***)(p + 0x60))[i];
        block = *(NaviTevBlock**)(mat + 0x2c);
        if (block) {
            u8* stage = block->getStage(3);
            if (stage) *(s16*)(stage + 6) = -1;
            if (update) {
                u8* dl = *(u8**)(mat + 0x48);
                int state = OSDisableInterrupts();
                GDInitGDLObj(lbl_802EE618, *(void**)dl, *(u32*)(dl + 8));
                __GDCurrentDL = lbl_802EE618;
                block->load();
                OSRestoreInterrupts(state);
                __GDCurrentDL = 0;
            }
        }
    }
}
#pragma pop
// dRes_info_c::~dRes_info_c, where it's inlined.
static inline void dRes_info_dtor(u8* info) {
    if (info != 0) {
        VObj800636F4_10* command = *(VObj800636F4_10**)(info + 0x10);
        if (command != 0) {
            if (command != 0) {
                command->Destroy(1);
            }
            *(u32*)(info + 0x10) = 0;
        } else if (*(u32*)(info + 0x14) != 0) {
            if (*(void**)(info + 0x1c) != 0) {
                fn_8000FA24(*(void**)(info + 0x1c));
                *(u32*)(info + 0x1c) = 0;
            }
            if (*(u32*)(info + 0x20) != 0) {
                *(u32*)(info + 0x20) = 0;
            }
            (*(VObj800636F4_14**)(info + 0x14))->Release();
            *(u32*)(info + 0x14) = 0;
        }
    }
}

// This file's strings are in .data in the original, in the order its functions use them.
#pragma push
#pragma readonly_strings off
// dRes_info_c::set: starts mounting <path><arcName>.arc.
static inline int dRes_info_set(u8* info, const char* arcName, const char* path, u8 mountDirection, u32 heap) {
    char fileName[40];
    fn_801E4250(fileName, sizeof(fileName), "%s%s.arc", path, arcName);
    *(void**)(info + 0x10) = mDoDvdThd_mountArchive_create(fileName, mountDirection, heap);
    if (*(void**)(info + 0x10) == 0) {
        return 0;
    }
    strncpy((char*)info, arcName, 0xe);
    return 1;
}

#pragma pop

extern "C" void* fn_80062D60(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027F2C0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F240;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F214;
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801AE194(void);
extern "C" void fn_80017FEC(int, u32, void*, void*, void*, int, int);
extern void* lbl_801F9320[];
extern void* lbl_80247404[];

extern "C" void* fn_80062DCC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027F240;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F214;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_80062E28(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80062E64(s16* p) {
    p[0] = 0;
    p[1] = 1;
    *(s32*)(p + 2) = 0;
}

extern "C" void* fn_80062E7C(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80062EB8(s16* p) {
    p[0] = 0;
    p[1] = 1;
    *(s32*)(p + 2) = 0;
}

extern "C" void* fn_80062ED0(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027F1FC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80062F18(void** p) {
    p[0] = lbl_8027F1FC;
    ((s16*)p)[2] = 0;
    ((s16*)p)[3] = 1;
    p[2] = 0;
}

extern "C" void* fn_80062F3C(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80062F78(s16* p) {
    p[0] = 0;
    p[1] = 1;
    *(s32*)(p + 2) = 0;
}

extern "C" void* fn_80062F90(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80062FCC(s16* p) {
    p[0] = 0;
    p[1] = 1;
    *(s32*)(p + 2) = 0;
}

#pragma push
#pragma use_lmw_stmw off
#pragma opt_propagation off
extern "C" int fn_80062FE4(void* p) {
    const char* strings = lbl_8027EDB0;
    void* heap;
    if (((dRes_info_c*)p)->mArchive == 0) {
        if (((dRes_info_c*)p)->mDMCommand == 0) {
            return -1;
        }
        if ((int)((dRes_info_c*)p)->mDMCommand->mIsDone == 0) {
            return 1;
        }
        ((dRes_info_c*)p)->mArchive = *(dRes_archive_c**)((u8*)((dRes_info_c*)p)->mDMCommand + 0x1c);
        ((dRes_info_c*)p)->mHeap = *(void**)((u8*)((dRes_info_c*)p)->mDMCommand + 0x20);
        if (((dRes_info_c*)p)->mDMCommand != 0) {
            ((dRes_info_c*)p)->mDMCommand->Destroy(1);
        }
        ((dRes_info_c*)p)->mDMCommand = 0;
        if (((dRes_info_c*)p)->mArchive == 0) {
            OSReport_Error(strings + 0x94, p);
            return -1;
        }
        if (((dRes_info_c*)p)->mHeap != 0) {
            ((dRes_info_c*)p)->mDataHeap = (JKRSolidHeap*)fn_8000F74C(0, ((dRes_info_c*)p)->mHeap, 0x20);
            if (((dRes_info_c*)p)->mDataHeap == 0) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), strings + 0x18, 848, (const char*)lbl_802FC7B8, strings + 0xc0);
                OSPanic(strings + 0x18, 848, lbl_802FC7BC);
            }
            fn_80061D84(p);
            fn_8000FAB4();
            fn_8000F9E8(((dRes_info_c*)p)->mDataHeap);
        } else {
            ((dRes_info_c*)p)->mDataHeap = (JKRSolidHeap*)fn_8000F894(0, 0);
            if (((dRes_info_c*)p)->mDataHeap == 0) {
                OSReport_Error(strings + 0xd0, p);
                return -1;
            }
            fn_80061D84(p);
            fn_8000FAB4();
            if (!lbl_802FF15C) {
                lbl_802FF158 = 1;
                lbl_802FF15C = 1;
            }
            if (!lbl_802FF164) {
                lbl_802FF160 = 1;
                lbl_802FF164 = 1;
            }
            s32 flag = lbl_802FF160;
            u8* solidHeap = (u8*)fn_8000F484();
            solidHeap[0x6c] = flag;
            lbl_802FF158 = 2;
            if (lbl_802FF158 == 0) {
                u32 size = *(u32*)((u8*)((dRes_info_c*)p)->mDataHeap + 0x38);
                heap = fn_8000F894(size - fn_80159DB4(((dRes_info_c*)p)->mHeap, ((dRes_info_c*)p)->mDataHeap) + 0x8c, 0);
                if (heap != 0) {
                    fn_8000F9E8(((dRes_info_c*)p)->mDataHeap);
                    ((dRes_info_c*)p)->mRes = 0;
                    fn_8000FA24(((dRes_info_c*)p)->mDataHeap);
                    fn_80061D84(p);
                    fn_8000FAB4();
                    fn_8000F9E8(heap);
                    ((dRes_info_c*)p)->mDataHeap = (JKRSolidHeap*)heap;
                } else {
                    fn_8000F9E8(((dRes_info_c*)p)->mDataHeap);
                }
            } else if (lbl_802FF158 == 1) {
                heap = fn_8000F894(fn_8000F9E8(((dRes_info_c*)p)->mDataHeap) + 0x10, 0);
                if (heap != 0) {
                    if (heap < ((dRes_info_c*)p)->mDataHeap) {
                        ((dRes_info_c*)p)->mRes = 0;
                        fn_8000FA24(((dRes_info_c*)p)->mDataHeap);
                        fn_80061D84(p);
                        fn_8000F9E8(heap);
                        ((dRes_info_c*)p)->mDataHeap = (JKRSolidHeap*)heap;
                    } else {
                        fn_8000FA24(heap);
                    }
                    fn_8000FAB4();
                }
            } else {
                fn_8000F9E8(((dRes_info_c*)p)->mDataHeap);
            }
            solidHeap = (u8*)fn_8000F484();
            solidHeap[0x6c] = 0;
        }
        u8* dataHeap = (u8*)((dRes_info_c*)p)->mDataHeap;
        u32 size = *(u32*)(dataHeap + 0x38);
        void* start = *(void**)(dataHeap + 0x30);
        DCFlushRangeNoSync(start, size);
    }
    return 0;
}
#pragma pop

extern "C" void fn_801E0D40(void* base, void* dtor, s32 size, s32 count);
extern "C" void* fn_800632A8(u8* p, s16 n) {
    if (p) {
        for (int i = 0; i < 64; i++) {
            u8* q = p + i * 0x24;
            u8* entry = q;
            if (entry) {
                VObj800636F4_10*& obj = *(VObj800636F4_10**)(entry + 0x10);
                VObj800636F4_14*& res = *(VObj800636F4_14**)(entry + 0x14);
                if (obj) {
                    if (obj) {
                        obj->Destroy(1);
                    }
                    obj = 0;
                } else if (res) {
                    if (*(void**)(entry + 0x1c)) {
                        fn_8000FA24(*(void**)(entry + 0x1c));
                        *(void**)(entry + 0x1c) = 0;
                    }
                    if (*(void**)(entry + 0x20)) {
                        *(void**)(entry + 0x20) = 0;
                    }
                    res->Release();
                    res = 0;
                }
            }
        }
        for (int i = 0; i < 64; i++) {
            u8* q = p + i * 0x24;
            if (q + 0x900) {
                VObj800636F4_10*& obj = *(VObj800636F4_10**)(q + 0x900 + 0x10);
                VObj800636F4_14*& res = *(VObj800636F4_14**)(q + 0x900 + 0x14);
                if (obj) {
                    if (obj) {
                        obj->Destroy(1);
                    }
                    obj = 0;
                } else if (res) {
                    if (*(void**)(q + 0x900 + 0x1c)) {
                        fn_8000FA24(*(void**)(q + 0x900 + 0x1c));
                        *(void**)(q + 0x900 + 0x1c) = 0;
                    }
                    if (*(void**)(q + 0x900 + 0x20)) {
                        *(void**)(q + 0x900 + 0x20) = 0;
                    }
                    res->Release();
                    res = 0;
                }
            }
        }
        fn_801E0D40(p + 0x900, (void*)&fn_80061968, 0x24, 64);
        fn_801E0D40(p, (void*)&fn_80061968, 0x24, 64);
        if (n > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

#pragma push
#pragma use_lmw_stmw off
#pragma readonly_strings off
extern "C" int fn_8006347C(void* arcName, void* infos, int infoNum, const char* path, u8 mountDirection, int heap) {
    u8* info = (u8*)fn_800637F0(arcName, (u8*)infos, infoNum);
    if (info == 0) {
        info = (u8*)fn_8006387C(infos, infoNum);
        if (info == 0) {
            // TODO: stand-in for the text at lbl_8027EDB0 + 0x268; only its size (0x48 bytes) is right.
            OSReport_Error("TODO <%s.arc> text of lbl_8027EDB0 + 0x268 not known yet, 0x48 bytes\n", arcName);
            dRes_info_dtor(info);
            return 0;
        }
        if (dRes_info_set(info, (const char*)arcName, path, mountDirection, heap) == 0) {
            // TODO: stand-in for the text at lbl_8027EDB0 + 0x2B0; only its size (0x38 bytes) is right.
            OSReport_Error("TODO <%s.arc> text of lbl_8027EDB0 + 0x2B0, 0x38 b.\n", arcName);
            dRes_info_dtor(info);
            return 0;
        }
    }
    ++*(u16*)(info + 0xe);
    return 1;
}
#pragma pop
extern "C" int fn_800636A0(void* a, u8* p, int n) {
    void* r = fn_800637F0(a, p, n);
    if (r == 0) {
        OSReport_Error(lbl_8027F098, a);
        return 1;
    }
    return fn_80062FE4(r);
}

extern char lbl_8027F0BC[];
#pragma dont_inline on
extern "C" int fn_800636F4(s32 a, void* p, s32 n) {
    u8* r = (u8*)fn_800637F0((void*)a, (u8*)p, n);
    if (r == 0) {
        OSReport_Error(lbl_8027F0BC, a);
        return 0;
    }
    u16 c = *(u16*)(r + 0xe) - 1;
    *(u16*)(r + 0xe) = c;
    if (c == 0 && r != 0) {
        VObj800636F4_10* obj = *(VObj800636F4_10**)(r + 0x10);
        if (obj != 0) {
            if (obj != 0) {
                obj->Destroy(1);
            }
            *(u32*)(r + 0x10) = 0;
        } else if (*(u32*)(r + 0x14) != 0) {
            if (*(void**)(r + 0x1c) != 0) {
                fn_8000FA24(*(void**)(r + 0x1c));
                *(u32*)(r + 0x1c) = 0;
            }
            if (*(u32*)(r + 0x20) != 0) {
                *(u32*)(r + 0x20) = 0;
            }
            (*(VObj800636F4_14**)(r + 0x14))->Release();
            *(u32*)(r + 0x14) = 0;
        }
    }
    return 1;
}
#pragma dont_inline reset

extern "C" void* fn_800637F0(void* a, u8* p, int n) {
    int i;
    for (i = 0; i < n; i++) {
        if ((int)*(u16*)(p + 0xe) != 0 && strcmp((const char*)a, (const char*)p) == 0) {
            return p;
        }
        p += 0x24;
    }
    return 0;
}

extern char lbl_8027EDB0[]; // this file's strings

extern char lbl_8027F124[];
extern char lbl_8027F148[];
static inline u8* dRes_findLoadedArchive(void* arcName, u8* infos, int infoNum) {
    u8* info = (u8*)fn_800637F0(arcName, infos, infoNum);
    if (info == 0) {
        OSReport_Error(lbl_8027F124, arcName);
        info = 0;
    } else if (*(void**)(info + 0x14) == 0) {
        OSReport_Error(lbl_8027F148, arcName);
        info = 0;
    }
    return info;
}

// dRes_control_c::getResInfoLoaded: the archive's entry, once it's mounted.
static inline u8* dRes_getResInfoLoaded(void* arcName, u8* infos, int infoNum, const char* strings) {
    u8* info = (u8*)fn_800637F0(arcName, infos, infoNum);
    if (info == 0) {
        OSReport_Error(strings + 0x374, arcName);
        info = 0;
    } else if (*(void**)(info + 0x14) == 0) {
        OSReport_Error(strings + 0x398, arcName);
        info = 0;
    }
    return info;
}

extern "C" int fn_8006387C(void* param_1, int param_2) {
    int i = 0;
    while (param_2 > i) {
        if (*(s16*)((u8*)param_1 + 0xe) == 0) {
            return (int)param_1;
        }
        param_1 = (void*)((u8*)param_1 + 0x24);
        i += 1;
    }
    return 0;
}

#pragma use_lmw_stmw off
extern "C" void* fn_800638A4(void* arcName, void* index, void* infos, s32 infoNum) {
    const char* strings = lbl_8027EDB0;
    u8* info = dRes_getResInfoLoaded(arcName, (u8*)infos, infoNum, strings);
    if (info == 0) {
        return info;
    }
    s32 fileNum = *(s32*)(*(u8**)(*(u8**)(info + 0x14) + 0x44) + 8);
    if ((s32)index >= fileNum) {
        OSReport_Error(strings + 0x3c0, arcName, index, fileNum);
        return 0;
    }
    return (*(void***)(info + 0x20))[(s32)index];
}

#pragma use_lmw_stmw off
extern "C" void fn_801604EC(void*, void*, s32);
#pragma use_lmw_stmw off
extern char lbl_8027F124[];
extern char lbl_8027F148[];
#pragma use_lmw_stmw off
extern "C" void* fn_800639B4(void* arcName, const char* name, u8* infos, s32 infoNum) {
    u8* info = dRes_findLoadedArchive(arcName, infos, infoNum);
    if (info == 0) {
        return info;
    }
    u8* archive = *(u8**)(info + 0x14);
    int fileNum = *(s32*)(*(u8**)(archive + 0x44) + 8);
    for (s32 i = 0; i < fileNum; i++) {
        if ((*(void***)(info + 0x20))[i]) {
            void* entry[3];
            fn_801604EC(*(void**)(info + 0x14), entry, i);
            if (strcmp(name, (const char*)entry[1]) == 0) {
                return (*(void***)(info + 0x20))[i];
            }
        }
    }
    return 0;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset

extern "C" int fn_80063AF8(u8* p, int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (*(u32*)(p + 0x10) != 0 && fn_80062FE4(p) > 0) {
            return 1;
        }
        p += 0x24;
    }
    return 0;
}

extern "C" void fn_80063B74(u8* p, void* a) {
    fn_801ACC40(*(void**)(p + 8), (int)*(u16*)(p + 4), a);
}

extern void* lbl_8027F214[];
extern "C" void* fn_80063BA4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027F214;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_80063BEC() {
    return 0;
}

extern void* lbl_8027F2AC[];
extern void* lbl_8027F2C0[];
extern void* lbl_8027F240[];
extern "C" void* fn_80063BF4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027F2AC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F2C0;
            if (ptr != nullptr) {
                *(void**)ptr = lbl_8027F240;
                if (ptr != nullptr) {
                    *(void**)ptr = lbl_8027F214;
                }
            }
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_80063C70(void) {
    return 8;
}

extern "C" f32 fn_80063C78(void* p) {
    return fn_801AB758(((f32*)p)[2]);
}

extern "C" void* fn_80063C9C(void* p) {
    void* lbl = lbl_8029B5D0;
    *(void**)p = lbl;
    fn_801E0DB8((u8*)p + 0x4, (void*)fn_80062FCC, (void*)fn_80062F90, 8, 2);
    fn_801E0DB8((u8*)p + 0x14, (void*)fn_80062F78, (void*)fn_80062F3C, 8, 8);
    fn_801E0DB8((u8*)p + 0x54, (void*)fn_80062F18, (void*)fn_80062ED0, 0xc, 8);
    fn_801E0DB8((u8*)p + 0xb4, (void*)fn_80062EB8, (void*)fn_80062E7C, 8, 4);
    fn_801E0DB8((u8*)p + 0xd4, (void*)fn_80062E64, (void*)fn_80062E28, 8, 4);
    fn_801AE124(p);
    *(void**)p = lbl_8027F308;
    *(u32*)((u8*)p + 0xf4) = 0;
    return p;
}

extern "C" void fn_801E0D40(void*, void*, s32, s32);
extern u8 lbl_8029B5D0[];
extern "C" void* fn_80063D90(void* p, s16 param_2) {
    if (p != 0) {
        *(void**)p = lbl_8029B5D0;
        fn_801E0D40((u8*)p + 0xd4, (void*)&fn_80062E28, 8, 4);
        fn_801E0D40((u8*)p + 0xb4, (void*)&fn_80062E7C, 8, 4);
        fn_801E0D40((u8*)p + 0x54, (void*)&fn_80062ED0, 0xc, 8);
        fn_801E0D40((u8*)p + 0x14, (void*)&fn_80062F3C, 8, 8);
        fn_801E0D40((u8*)p + 0x4, (void*)&fn_80062F90, 8, 2);
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_80063E60(void* param_1, void* param_2) {
    fn_801AE194();
    u32 fn_addr = *(u32*)((u8*)param_1 + 0xf4);
    if (fn_addr != 0) {
        ((void (*)(void*, void*))(fn_addr))(param_1, param_2);
    }
}

extern u8 lbl_8027F308[];
extern "C" void* fn_80063EB4(void* p, s16 param_2) {
    if (p != 0) {
        *(void**)p = lbl_8027F308;
        if (p != 0) {
            *(void**)p = lbl_8029B5D0;
            fn_801E0D40((u8*)p + 0xd4, (void*)&fn_80062E28, 8, 4);
            fn_801E0D40((u8*)p + 0xb4, (void*)&fn_80062E7C, 8, 4);
            fn_801E0D40((u8*)p + 0x54, (void*)&fn_80062ED0, 0xc, 8);
            fn_801E0D40((u8*)p + 0x14, (void*)&fn_80062F3C, 8, 8);
            fn_801E0D40((u8*)p + 0x4, (void*)&fn_80062F90, 8, 2);
        }
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_80063F94(void) {
    u8* ptr = (u8*)&lbl_801F9320;
    for (int i = 0; i < 0x1d; i++) {
        f32 floats[3];
        s16 shorts[3];
        
        floats[0] = *(f32*)(ptr + 0x4);
        floats[1] = *(f32*)(ptr + 0x8);
        floats[2] = *(f32*)(ptr + 0xc);
        
        shorts[0] = *(s16*)(ptr + 0x10);
        shorts[1] = *(s16*)(ptr + 0x12);
        shorts[2] = *(s16*)(ptr + 0x14);
        
        u8 b = *(u8*)(ptr + 0x2);
        s16 first = *(s16*)(ptr + 0x0);
        u32 u = *(u32*)(ptr + 0x18);
        
        fn_80017FEC((int)first, u, floats, shorts, 0, (int)(s8)b, 0);
        ptr += 0x1c;
    }
}

extern "C" void fn_80064030(void* param_1) {
    *(void**)param_1 = lbl_80247404;
    u16 zero = 0;
    u16 val_258 = 0x258;
    u8 one = 1;
    *(u16*)((u8*)param_1 + 0x28) = zero;
    *(u16*)((u8*)param_1 + 0x2a) = val_258;
    *(u8*)((u8*)param_1 + 0x2c) = one;
}

extern void* lbl_80247544[];
extern f32 lbl_801F96C4[];
extern "C" void* fn_8004F1E4(void* ptr, s16 param_2);
extern "C" void* fn_80064058(void* p) {
    *(void**)p = lbl_80247544;
    fn_801E0DB8((u8*)p + 4, fn_80064030, fn_8004F1E4, 0x30, 0x1d);
    f32* src = lbl_801F96C4;
    u8* dst = (u8*)p;
    f32 a, b, c;
    for (int i = 0x1d; i > 0; i--) {
        a = src[0];
        b = src[1];
        *(f32*)(dst + 0x8) = a;
        c = src[2];
        *(f32*)(dst + 0xc) = b;
        a = src[3];
        *(f32*)(dst + 0x10) = c;
        b = src[4];
        *(f32*)(dst + 0x14) = a;
        a = src[5];
        *(f32*)(dst + 0x18) = b;
        *(f32*)(dst + 0x1c) = a;
        src += 6;
        dst += 0x30;
    }
    return p;
}

extern char lbl_8027F318[];
extern char lbl_802FC800;
extern char lbl_802FC808;
extern char lbl_802FC80C;
extern void* lbl_8027F6DC[];
extern void* lbl_8027F6D0[];
extern f32 lbl_80300378;
extern "C" void* fn_80011CF4(void*, s32, u32);
extern "C" void fn_8000E7B0(void*, void*, int, int, int, int, int, f32);
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, const char*, s32, const char*, ...);
extern "C" int fn_800641AC(u8*);
extern "C" int fn_80064100(u8* p) {
    return fn_800641AC(p);
}

#pragma dont_inline on
extern "C" int fn_80064120(u8* p) {
    if ((*(u32*)(p + 0xf8) & 8) == 0) {
        if (p != nullptr) {
            fn_800175B8(p);
        }
        *(u32*)(p + 0xf8) |= 8;
    }
    if ((u8)fn_800183AC(p, (void*)fn_80064100, lbl_801F9650[*(s8*)(p + 0x240)])) {
        return fn_80064430(p);
    }
    return 5;
}

extern "C" int fn_800641AC(u8* p) {
    u8* ctrl = (u8*)lbl_802B7CA0 + 0x2200;
    char* str = lbl_8027F318;
    p[0x255] = *(u32*)(p + 0xb0);
    void* res = fn_800638A4(&lbl_802FC800, ((void**)str)[151 + *(s8*)(p + 0x240)], ctrl, 0x40);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x2d0, 430, (const char*)&lbl_802FC808, str + 0x2e4);
        OSPanic(str + 0x2d0, 430, &lbl_802FC80C);
    }
    *(void**)(p + 0x24c) = fn_80011CF4(res, 0, 0x11020203);
    if (!*(void**)(p + 0x24c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x2d0, 433, (const char*)&lbl_802FC808, str + 0x2f8);
        OSPanic(str + 0x2d0, 433, &lbl_802FC80C);
    }
    s8 kind = *(s8*)(p + 0x240);
    if (kind == 27 || (int)*(s8*)(p + 0x240) == 28 || kind == 10) {
        int id;
        if (kind == 27) id = 16;
        else if (kind == 28) id = 17;
        else id = 15;
        void** anim = (void**)::operator new(16);
        if (anim) {
            anim[0] = lbl_8027F6DC;
            anim[1] = 0;
            anim[0] = lbl_8027F6D0;
            anim[3] = 0;
        }
        *(void**)(p + 0x250) = anim;
        if (!*(void**)(p + 0x250)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x2d0, 455, (const char*)&lbl_802FC808, str + 0x308);
            OSPanic(str + 0x2d0, 455, &lbl_802FC80C);
        }
        void* animRes = fn_800638A4(&lbl_802FC800, (void*)id, ctrl, 0x40);
        if (!animRes) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x2d0, 458, (const char*)&lbl_802FC808, str + 0x318);
            OSPanic(str + 0x2d0, 458, &lbl_802FC80C);
        }
        fn_8000E7B0(*(void**)(p + 0x250), animRes, 1, 1, 0, -1, 0, lbl_80300378);
    }
    return 1;
}

#pragma dont_inline reset

extern void* lbl_8027F6DC[];
extern "C" void* fn_800643E8(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027F6DC;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern u8 lbl_802FF168;
extern Vec lbl_8027F63C;
extern "C" void fn_800645A8(u8*);
extern "C" int fn_80064630(u8*, u32*, void*);
extern "C" int fn_80064430(u8* p) {
    lbl_802FF168 = FALSE;
    *(u8**)(p + 0x15c) = *(u8**)(p + 0x24c) + 0x24;
    u8* base = (u8*)lbl_802BF814;
    u8* src;
    src = base + (*(s8*)(p + 0x240) % 29) * 0x30;
    {
        f32 x, y, z;
        z = *(f32*)(src + 0x3e4 + 8);
        y = *(f32*)(src + 0x3e4 + 4);
        x = *(f32*)(src + 0x3e4);
        Vec* dst = (Vec*)(p + 0x160);
        dst->x = x;
        dst->y = y;
        dst->z = z;
    }
    src = base + (*(s8*)(p + 0x240) % 29) * 0x30;
    {
        f32 x, y, z;
        z = *(f32*)(src + 0x3f0 + 8);
        y = *(f32*)(src + 0x3f0 + 4);
        x = *(f32*)(src + 0x3f0);
        Vec* dst = (Vec*)(p + 0x16c);
        dst->x = x;
        dst->y = y;
        dst->z = z;
    }
    Vec* pos = (Vec*)((u8*)lbl_802BF814 + (*(s8*)(p + 0x240) % 29) * 0x30 + 0x3fc);
    pos->x = *(f32*)(p + 0x100);
    pos->y = *(f32*)(p + 0x104);
    pos->z = *(f32*)(p + 0x108);
    *(s8*)(p + 0x256) = 0;
    if ((*(s8*)(p + 0x240)) == 27 || (*(s8*)(p + 0x240)) == 28 || (*(s8*)(p + 0x240)) == 10) {
        Vec v = lbl_8027F63C;
        fn_80064630(p, (u32*)&v, 0);
    }
    fn_800645A8(p);
    return 4;
}

extern "C" void fn_800645A8(u8* p) {
    u8* q = *(u8**)(p + 0x24c);
    *(f32*)(q + 0x18) = *(f32*)(p + 0x144);
    *(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
    *(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
    fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x24c) + 0x24);
}

struct Unk8027FC14 {
    u32 a;
    u32 b;
    u32 c;
};
extern struct Unk8027FC14 lbl_8027FC14;
struct StateObj_80067840;
typedef void (StateObj_80067840::*StateFunc_80067840)(s32);
struct StateObj_80067840 {
    u8 pad[0x282];
    s8 m_state;
    u8 pad2;
    StateFunc_80067840 m_func;
};
extern "C" int fn_801E10A0(void* p, void* q = 0);
extern "C" int fn_801E1070(void* p);
extern "C" void fn_801E10DC(void* p, void* q);
extern "C" int fn_80064630(u8* p, u32* src, void* arg) {
    if (fn_801E10A0(p + 0x258)) {
        if (fn_801E1070(p + 0x258)) {
            *(s8*)(p + 0x254) = -1;
            fn_801E10DC(p, arg);
        }
        *(u32*)(p + 0x258) = src[0];
        *(u32*)(p + 0x25c) = src[1];
        *(u32*)(p + 0x260) = src[2];
        *(s8*)(p + 0x254) = 0;
        fn_801E10DC(p, arg);
    }
    return 1;
}

extern "C" BOOL fn_800646E4(s8* p) {
    if (p[0x254] == 0) {
        p[0x254]++;
    }
    return TRUE;
}

extern "C" int fn_8000D6F4(void* animation);
extern "C" s16 fn_80015CA4(s16* timer);
extern "C" int fn_80064C40(s16, s16);
extern f32 lbl_80300378;
extern f32 lbl_8030037C;
extern "C" s32 fn_80064700(u8 *p) {
    u8 kind;
    u8 *entry;
    u8 *entry2;

    if (*(s8*)(p + 0x254) == 0) {
        *(s16*)(p + 0x264) = 0;
        *(s16*)(p + 0x266) = 0;
        *(f32*)(*(u8**)(*(u8**)(p + 0x250) + 4) + 0xC) = 0.0f;
        *(s8*)(p + 0x254) += 1;
    } else if (*(s8*)(p + 0x254) != -1) {
        if (fn_8000D6F4(*(void**)(p + 0x250)) != 0) {
            kind = *(s8*)(p + 0x240);
            if ((s8) kind == 0xA) {
                if (fn_80015CA4((s16*)(p + 0x264)) == 0) {
                    *(f32*)(*(u8**)(*(u8**)(p + 0x250) + 4) + 0xC) = (f32) lbl_80300378;
                    entry = (u8*)lbl_802BF814 + ((*(s8*)(p + 0x240) % 29) * 0x30);
                    *(s16*)(p + 0x264) = fn_80064C40(*(s16*)(entry + 0x408), *(s16*)(entry + 0x40A));
                }
            } else if ((s8) kind == 0x1C) {
                lbl_802FF168 = 0;
                if (fn_80015CA4((s16*)(p + 0x264)) == 0) {
                    *(f32*)(*(u8**)(*(u8**)(p + 0x250) + 4) + 0xC) = (f32) lbl_80300378;
                    entry2 = (u8*)lbl_802BF814 + ((*(s8*)(p + 0x240) % 29) * 0x30);
                    *(s16*)(p + 0x264) = fn_80064C40(*(s16*)(entry2 + 0x408), *(s16*)(entry2 + 0x40A));
                    *(s16*)(p + 0x266) = 0x1E;
                }
            } else if ((u8) lbl_802FF168 != 0) {
                *(f32*)(*(u8**)(*(u8**)(p + 0x250) + 4) + 0xC) = (f32) lbl_80300378;
            }
        } else if (((s32) *(s8*)(p + 0x240) == 0x1C) && (fn_80015CA4((s16*)(p + 0x266)) == 0)) {
            lbl_802FF168 = 1;
        }
    }
    return 1;
}

// The actor fn_80064120 creates, with its state function.
struct StateObj_800648F4;
typedef void (StateObj_800648F4::*StateFunc_800648F4)(s32);
struct StateObj_800648F4 {
    /* 0x000 */ u8 unk_0x000[0x254];
    /* 0x254 */ s8 m_state;
    /* 0x255 */ u8 unk_0x255[3];
    /* 0x258 */ StateFunc_800648F4 m_func;
};
extern StateFunc_800648F4 lbl_8027F648; // fn_800646E4
// Same steps as fn_80064630, for a caller that already holds the address of the state function.
static inline void changeAction_800648F4(StateObj_800648F4* self, StateFunc_800648F4* cur, StateFunc_800648F4 func) {
    if (*cur != func) {
        if (*cur) {
            self->m_state = -1;
            (self->**cur)(0);
        }
        *cur = func;
        self->m_state = 0;
        (self->**cur)(0);
    }
}

// The settings (0x30 bytes each) of the actor fn_80064120 creates.
struct Param_800648F4 {
    /* 0x00 */ u8 unk_0x00[4];
    /* 0x04 */ Vec unk_0x04;
    /* 0x10 */ Vec unk_0x10;
    /* 0x1C */ Vec pos;
    /* 0x28 */ s16 unk_0x28;
    /* 0x2A */ s16 unk_0x2A;
    /* 0x2C */ u8 unk_0x2C[4];
};
struct ParamTable_800648F4 {
    /* 0x000 */ u8 unk_0x000[0x3E0];
    /* 0x3E0 */ Param_800648F4 params[29];
};
static inline Param_800648F4* getParam_800648F4(int kind) {
    return &((ParamTable_800648F4*)lbl_802BF814)->params[kind % 29];
}
static inline void setVec_800648F4(Vec* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}
// Runs the state function, which is `func` until another is set.
static inline void execAction_800648F4(StateObj_800648F4* self, StateFunc_800648F4* cur, StateFunc_800648F4* func) {
    if (!*cur) {
        changeAction_800648F4(self, cur, *func);
    }
    (self->**cur)(0);
}

extern "C" int fn_80064120(u8* p);
extern "C" void fn_800648CC(u8* p) {
    fn_80064120(p);
}

extern "C" BOOL fn_800648EC(void)
{
    return TRUE;
}

extern "C" BOOL fn_800648F4(u8* p) {
    u8* base = (u8*)lbl_802BF814;
    u8* src;
    src = base + (*(s8*)(p + 0x240) % 29) * 0x30;
    setVec_800648F4((Vec*)(p + 0x160), *(f32*)(src + 0x3e4), *(f32*)(src + 0x3e8), *(f32*)(src + 0x3ec));
    src = base + (*(s8*)(p + 0x240) % 29) * 0x30;
    setVec_800648F4((Vec*)(p + 0x16c), *(f32*)(src + 0x3f0), *(f32*)(src + 0x3f4), *(f32*)(src + 0x3f8));
    Vec* pos = (Vec*)((u8*)lbl_802BF814 + (*(s8*)(p + 0x240) % 29) * 0x30 + 0x3fc);
    *(f32*)(p + 0x128) = pos->x;
    *(f32*)(p + 0x12c) = pos->y;
    *(f32*)(p + 0x130) = pos->z;
    StateFunc_800648F4* cur = (StateFunc_800648F4*)(p + 0x258);
    if (!*cur) {
        changeAction_800648F4((StateObj_800648F4*)p, cur, lbl_8027F648);
    }
    (((StateObj_800648F4*)p)->**cur)(0);
    fn_800645A8(p);
    return TRUE;
}

extern "C" int fn_80064B20(u8* p) {
    *(u32*)(g_j3dSys + 0x48) = *(u32*)((u8*)lbl_802B7CA0 + 0x142c);
    *(u32*)(g_j3dSys + 0x4c) = *(u32*)((u8*)lbl_802B7CA0 + 0x1430);
    fn_80041268(*(void**)(p + 0x24c), p + 0x180, 5);
    if (*(s8*)(p + 0x240) == 0x1b || *(s8*)(p + 0x240) == 0x1c || *(s8*)(p + 0x240) == 0xa) {
        fn_8000EB8C(*(void**)(p + 0x250), *(void**)(*(u8**)(p + 0x24c) + 4),
                    *(f32*)(*(u8**)(*(u8**)(p + 0x250) + 4) + 0x10));
    }
    fn_8000EBB8(*(void**)(p + 0x24c));
    *(u32*)(g_j3dSys + 0x48) = *(u32*)((u8*)lbl_802B7CA0 + 0x1434);
    *(u32*)(g_j3dSys + 0x4c) = *(u32*)((u8*)lbl_802B7CA0 + 0x1438);
    return 1;
}

extern "C" BOOL fn_80064BDC(void)
{
    return TRUE;
}

extern void* lbl_8027F6D0[];
extern "C" void* fn_80064BE4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027F6D0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F6DC;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" int fn_80064C40(s16 a, s16 b) {
    f32 x = fn_80116064((f32)b);
    return (int)((f32)a + x);
}

extern void* lbl_8027FB48[];
extern "C" void* fn_80064CBC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027FB48;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F6DC;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_801163D4(void* a, void* b);
extern "C" void fn_80017FCC(void* p);
extern u8 lbl_802804C0[];
extern u8 lbl_80280418[];
extern f32 lbl_80300478;
extern "C" void* fn_80064D18(void** p) {
    p[0] = lbl_8027F6DC;
    p[1] = 0;
    p[0] = lbl_8027FB48;
    p[2] = 0;
    return p;
}

extern void* lbl_8027FB70[];
extern "C" void* fn_80064D40(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027FB70;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F6DC;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void fn_80064DC4(void** p) {
    void* z = 0;
    void* a = lbl_8027F6DC;
    void* b = lbl_8027F6D0;
    p[0] = a;
    p[1] = z;
    p[0] = b;
    p[3] = z;
}

// The actor of fn_80064E0C with its animations, built in place by its inline constructor.
struct AnmBase_80064E0C {
    void* vtbl;
    void* model;
    AnmBase_80064E0C() {
        vtbl = lbl_8027F6DC;
        model = 0;
    }
};
struct BckAnm_80064E0C : AnmBase_80064E0C {
    u8 unk_0x8[4];
    void* anm;
    BckAnm_80064E0C() {
        vtbl = lbl_8027F6D0;
        anm = 0;
    }
    ~BckAnm_80064E0C() { vtbl = lbl_8027F6DC; }
};
struct BtkAnm_80064E0C : AnmBase_80064E0C {
    void* anm;
    BtkAnm_80064E0C() {
        vtbl = lbl_8027FB70;
        anm = 0;
    }
    ~BtkAnm_80064E0C() { vtbl = lbl_8027F6DC; }
};
struct BrkAnm_80064E0C : AnmBase_80064E0C {
    void* anm;
    BrkAnm_80064E0C() {
        vtbl = lbl_8027FB48;
        anm = 0;
    }
    ~BrkAnm_80064E0C() { vtbl = lbl_8027F6DC; }
};
extern "C" void* fn_80064D9C(void** p);
struct BckAnms_80064E0C {
    u8 anms[4][0x10];
    BckAnms_80064E0C() { fn_801E0DB8(this, (void*)fn_80064DC4, (void*)fn_80064BE4, 0x10, 4); }
};
struct BtkAnms_80064E0C {
    u8 anms[4][0xc];
    BtkAnms_80064E0C() { fn_801E0DB8(this, (void*)fn_80064D9C, (void*)fn_80064D40, 0xc, 4); }
};
struct BrkAnms_80064E0C {
    u8 anms[4][0xc];
    BrkAnms_80064E0C() { fn_801E0DB8(this, (void*)fn_80064D18, (void*)fn_80064CBC, 0xc, 4); }
};
struct ActorBase_80064E0C {
    u8 unk_0x0[0xf8];
    u32 condition;
    u8 unk_0xfc[0x29c - 0xfc];
    ActorBase_80064E0C() { fn_800175B8(this); }
    ~ActorBase_80064E0C() {}
};
struct Actor_80064E0C : ActorBase_80064E0C {
    BckAnms_80064E0C bckAnms;
    BckAnm_80064E0C bck0;
    BckAnm_80064E0C bck1;
    BckAnm_80064E0C bck2;
    BckAnm_80064E0C bck3;
    BckAnm_80064E0C bck4;
    BckAnm_80064E0C bck5;
    BtkAnms_80064E0C btkAnms;
    BtkAnm_80064E0C btk;
    BrkAnms_80064E0C brkAnms;
    BrkAnm_80064E0C brk;
    void* operator new(unsigned long, void* buf) { return buf; }
};
extern "C" s32 fn_80065DA0(u8* p);

extern "C" void fn_80064FB0(void);
extern "C" void fn_80064DEC(void) {
    fn_80064FB0();
}

#pragma push
#pragma opt_propagation off
extern "C" s32 fn_80064E0C(u8* p) {
    if (!(*(u32*)(p + 0xf8) & 8)) {
        new (p) Actor_80064E0C;
        *(u32*)(p + 0xf8) |= 8;
    }
    if ((u8)fn_800183AC(p, (void*)fn_80064DEC, (void*)0x4fcc0)) {
        return fn_80065DA0(p);
    }
    return 5;
}
#pragma pop
extern "C" void fn_8000C8A4(void* m, s32 a, s32 b, s32 c);
extern "C" void fn_8006686C(u8* p);
extern "C" int fn_8000D6F4(void* self);
#pragma dont_inline on
extern "C" s32 fn_80065DA0(u8* p) {
    fn_8006686C(p);
    return 4;
}
#pragma dont_inline reset

extern "C" void fn_800667B4(u8* p) {
    u8* a;
    u8* b;
    s32 i;

    a = p;
    b = p;
    for (i = 0; i < 4; i++, a += 0x10, b += 0xc) {
        fn_8000D6F4(a + 0x29c);
        fn_8000D6F4(b + 0x33c);
        fn_8000D6F4(b + 0x378);
    }
    fn_8000D6F4(p + 0x2dc);
    fn_8000D6F4(p + 0x36c);
    fn_8000D6F4(p + 0x3a8);
    fn_8000D6F4(p + 0x2ec);
    fn_8000D6F4(p + 0x2fc);
    fn_8000D6F4(p + 0x30c);
    fn_8000D6F4(p + 0x31c);
    fn_8000D6F4(p + 0x32c);
}

#pragma use_lmw_stmw off
extern "C" void fn_8006686C(u8* p) {
    struct Model {
        u8 unk_0x00[0x18];
        Vec scale;
        f32 mtx[3][4];
    };
    Model* model;
    for (int i = 0; i < 4; i++) {
        model = *(Model**)(p + i * 4 + 0x250);
        model->scale.x = *(f32*)(p + 0x144);
        model->scale.y = *(f32*)(p + 0x148);
        model->scale.z = *(f32*)(p + 0x14c);
    }
    model = *(Model**)(p + 0x260);
    model->scale.x = *(f32*)(p + 0x144);
    model->scale.y = *(f32*)(p + 0x148);
    model->scale.z = *(f32*)(p + 0x14c);
    model = *(Model**)(p + 0x264);
    model->scale.x = *(f32*)(p + 0x144);
    model->scale.y = *(f32*)(p + 0x148);
    model->scale.z = *(f32*)(p + 0x14c);
    model = *(Model**)(p + 0x268);
    model->scale.x = *(f32*)(p + 0x144);
    model->scale.y = *(f32*)(p + 0x148);
    model->scale.z = *(f32*)(p + 0x14c);
    model = *(Model**)(p + 0x26c);
    model->scale.x = *(f32*)(p + 0x144);
    model->scale.y = *(f32*)(p + 0x148);
    model->scale.z = *(f32*)(p + 0x14c);
    model = *(Model**)(p + 0x270);
    model->scale.x = *(f32*)(p + 0x144);
    model->scale.y = *(f32*)(p + 0x148);
    model->scale.z = *(f32*)(p + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
    fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
    for (int i = 0; i < 4; i++) {
        fn_801C5D74(g_mDoMtx_stack_now, (*(Model**)(p + i * 4 + 0x250))->mtx);
    }
    fn_801C5D74(g_mDoMtx_stack_now, (*(Model**)(p + 0x260))->mtx);
    fn_801C5D74(g_mDoMtx_stack_now, (*(Model**)(p + 0x264))->mtx);
    fn_801C5D74(g_mDoMtx_stack_now, (*(Model**)(p + 0x268))->mtx);
    fn_801C5D74(g_mDoMtx_stack_now, (*(Model**)(p + 0x26c))->mtx);
    fn_801C5D74(g_mDoMtx_stack_now, (*(Model**)(p + 0x270))->mtx);
    fn_801C5D74(g_mDoMtx_stack_now, (*(Model**)(p + 0x274))->mtx);
}
#pragma use_lmw_stmw reset

extern "C" void fn_80066A80(StateObj80066A80* self, s32 param) {
    if (!self->m_func) {
        StateFunc80066A80 f = lbl_8027FAC0;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_3ba = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_3ba = 0;
            (self->*self->m_func)(0);
        }
    }
    (self->*self->m_func)(param);
}

extern "C" BOOL fn_80066B6C(char* p) {
    if (p[0x3ba] == 0) {
        p[0x3ba]++;
    }
    return TRUE;
}

extern "C" s32 fn_80064E0C(u8* p);
#pragma dont_inline on
extern "C" void fn_80066B88(u8* p) {
    fn_80064E0C(p);
}
#pragma dont_inline reset

extern "C" BOOL fn_80066BA8(u8* p) {
    void* obj;

    obj = *(void**)(p + 0x288);
    if (obj) {
        *(u32*)((u8*)obj + 0xf4) |= 1;
        *(s32*)((u8*)obj + 0x24) = 1;
        *(void**)(p + 0x288) = 0;
    }
    obj = *(void**)(p + 0x28c);
    if (obj) {
        *(u32*)((u8*)obj + 0xf4) |= 1;
        *(s32*)((u8*)obj + 0x24) = 1;
        *(void**)(p + 0x28c) = 0;
    }
    p += 8;
    obj = *(void**)(p + 0x288);
    if (obj) {
        *(u32*)((u8*)obj + 0xf4) |= 1;
        *(s32*)((u8*)obj + 0x24) = 1;
        *(void**)(p + 0x288) = 0;
    }
    obj = *(void**)(p + 0x28c);
    if (obj) {
        *(u32*)((u8*)obj + 0xf4) |= 1;
        *(s32*)((u8*)obj + 0x24) = 1;
        *(void**)(p + 0x28c) = 0;
    }
    obj = *(void**)(p + 0x290);
    if (obj) {
        *(u32*)((u8*)obj + 0xf4) |= 1;
        *(s32*)((u8*)obj + 0x24) = 1;
        *(void**)(p + 0x290) = 0;
    }
    return 1;
}

extern "C" void fn_80066748(void);
extern "C" void fn_80066C5C(void) {
    fn_80066748();
}

extern "C" void fn_80065DC4(void);
extern "C" void fn_80066C7C(void) {
    fn_80065DC4();
}

extern "C" BOOL fn_80066C9C(void);
extern "C" BOOL fn_80066C9C(void)
{
    return TRUE;
}

extern void* lbl_8027FBE0[];
extern "C" void* fn_80066CA4(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027FBE0;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern u8 lbl_80247308[];
extern "C" void fn_80066CEC(void** p) {
    p[0] = lbl_80247308;
    *(u16*)(p + 1) = 0;
}

extern "C" void fn_80066DBC(void);
extern "C" void fn_80066D04(void) {
    fn_80066DBC();
}

extern "C" s16 fn_80115DF4(f32 y, f32 x);
extern "C" void fn_800677B8(u8*);
extern "C" f32 fn_80067EB0(f32, f32);
extern "C" s16 fn_80115DF4(f32 y, f32 x);
extern f32 lbl_803003A0;
#pragma push
#pragma dont_inline on
extern "C" s32 fn_800673B8(u8 *arg0)
{
  u8 *new_var;
  s8 temp_r0;
  if (((s32) (*((s8 *) (arg0 + 0x240)))) == 6)
  {
    *((f32 *) (arg0 + 0x26C)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x80)));
    *((f32 *) (arg0 + 0x270)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x84)));
    *((f32 *) (arg0 + 0x274)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x88)));
    *((f32 *) (arg0 + 0x234)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x8C)));
    *((f32 *) (arg0 + 0x154)) = fn_80067EB0(*((f32 *) (((u8 *) lbl_802BF814) + 0x90)), *((f32 *) (((u8 *) lbl_802BF814) + 0x94)));
    *((f32 *) (arg0 + 0x230)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x7C)));
  }
  else
  {
    *((f32 *) (arg0 + 0x26C)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x64)));
    *((f32 *) (arg0 + 0x270)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x68)));
    *((f32 *) (arg0 + 0x274)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x6C)));
    *((f32 *) (arg0 + 0x234)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x70)));
    *((f32 *) (arg0 + 0x154)) = fn_80067EB0(*((f32 *) (((u8 *) lbl_802BF814) + 0x74)), *((f32 *) (((u8 *) lbl_802BF814) + 0x78)));
    *((f32 *) (arg0 + 0x230)) = (f32) (*((f32 *) (((u8 *) lbl_802BF814) + 0x60)));
    temp_r0 = *((s8 *) (arg0 + 0x240));
    if (((s8) temp_r0) == 7)
    {
      *((s16 *) (arg0 + 0x13C)) = (s16) (((s16) fn_80064C40(0, 0xFF)) << 8);
    }
    else
      if (((s8) temp_r0) != 8)
    {
      new_var = ((u8 *) lbl_802BF814) + 0x10;
      *((s16 *) (arg0 + 0x13C)) = (s16) ((*((s16 *) (new_var + (((*((s8 *) (arg0 + 0x240))) % 9) * 8)))) + fn_80115DF4(*((f32 *) (arg0 + 0x230)), *((f32 *) (arg0 + 0x154))));
    }
  }
  *((f32 *) (arg0 + 0x128)) = (f32) (*((f32 *) (arg0 + 0x100)));
  *((f32 *) (arg0 + 0x12C)) = (f32) (*((f32 *) (arg0 + 0x104)));
  *((f32 *) (arg0 + 0x130)) = (f32) (*((f32 *) (arg0 + 0x108)));
  *((f32 *) (arg0 + 0x278)) = (f32) (*((f32 *) (arg0 + 0x144)));
  f32 temp_f2 = *((f32 *) (arg0 + 0x278));
  f32 temp_f1 = temp_f2 * (*((f32 *) (((u8 *) lbl_802BF814) + 0x5C)));
  *((f32 *) (arg0 + 0x27C)) = temp_f1;
  *((f32 *) (arg0 + 0x144)) = 0.0f;
  *((f32 *) (arg0 + 0x148)) = 0.0f;
  *((f32 *) (arg0 + 0x14C)) = 0.0f;
  *((int *) (arg0 + 0x260)) = 0;
  *((int *) (arg0 + 0x264)) = 0;
  fn_800677B8(arg0);
  return 4;
}

extern "C" void fn_80067840(StateObj_80067840*, s32);
extern "C" void fn_80067B74(u8*);
extern "C" void fn_80132450(s16, s16, s16, void*);
extern "C" int fn_80067564(u8* p) {
    s8 mode = *(s8*)(p + 0x240);
    if (!mode || mode == 7) {
        if (!*(u8**)(p + 0x260)) {
            *(u8**)(p + 0x260) = g_dPa_control ? (u8*)dPa_control_set(g_dPa_control, 1, 0xA0, p + 0x128, p + 0x13C, p + 0x144, 255, 0, 0, 0, 0) : 0;
        }
    } else if (mode == 8) {
        if (!*(u8**)(p + 0x260)) {
            *(u8**)(p + 0x260) = g_dPa_control ? (u8*)dPa_control_set(g_dPa_control, 1, 0x95, p + 0x128, p + 0x13C, p + 0x144, 255, 0, 0, 0, 0) : 0;
        }
        if (!*(u8**)(p + 0x264)) {
            *(u8**)(p + 0x264) = g_dPa_control ? (u8*)dPa_control_set(g_dPa_control, 1, 0x96, p + 0x128, p + 0x13C, p + 0x144, 255, 0, 0, 0, 0) : 0;
        }
    }
    fn_80067B74(p);
    fn_80067840((StateObj_80067840*)p, 0);
    u8* q = p;
    s16 z = *(s16*)(p + 0x140);
    s16 y = *(s16*)(p + 0x13E);
    s16 x = *(s16*)(p + 0x13C);
    f32 a = *(f32*)(p + 0x128);
    f32 b = *(f32*)(p + 0x12c);
    f32 c = *(f32*)(p + 0x130);
    f32 d = *(f32*)(p + 0x144);
    f32 sy = *(f32*)(p + 0x148);
    f32 f = *(f32*)(p + 0x14c);
    for (int i = 0; i < 2; i++, q += 4) {
        if (*(u8**)(q + 0x260)) {
            u8* emitter = *(u8**)(q + 0x260);
            *(f32*)(emitter + 0xA4) = a;
            *(f32*)(emitter + 0xA8) = b;
            *(f32*)(emitter + 0xAC) = c;
            fn_80132450(x, y, z, (*(u8**)(q + 0x260)) + 0x68);
            u8* e = *(u8**)(q + 0x260);
            *(f32*)(e + 0x98) = d;
            *(f32*)(e + 0x9C) = sy;
            *(f32*)(e + 0xA0) = f;
            *(f32*)(e + 0xB0) = d;
            *(f32*)(e + 0xB4) = sy;
        }
    }
    fn_800677B8(p);
    return 1;
}

#pragma pop
extern "C" void fn_800677B8(u8* p) {
    u8* q = *(u8**)(p + 0x24c);
    *(f32*)(q + 0x18) = *(f32*)(p + 0x144);
    *(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
    *(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
    fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x24c) + 0x24);
}

extern "C" void fn_80067840(StateObj_80067840* self, s32 arg) {
    struct Unk8027FC14 tbl;
    if (fn_801E1070(&self->m_func) == 0) {
        tbl = lbl_8027FC14;
        if (fn_801E10A0(&self->m_func, &tbl) != 0) {
            if (fn_801E1070(&self->m_func) != 0) {
                self->m_state = -1;
                (self->*self->m_func)(0);
            }
            *(struct Unk8027FC14*)&self->m_func = tbl;
            self->m_state = 0;
            (self->*self->m_func)(0);
        }
    }
    (self->*self->m_func)(arg);
}

extern "C" s32 fn_8006792C(StateObj8006792C* self) {
    if (self->m_282 == 0) {
        self->m_296 = self->m_280;
        self->m_282++;
    } else if (self->m_282 != -1 && fn_80067E94(&self->m_296) == 0) {
        StateFunc8006792C f = lbl_8027FC20;
        if (fn_801E10A0(&self->m_284, &f) != 0) {
            if (fn_801E1070(&self->m_284)) {
                self->m_282 = -1;
                (self->*self->m_284)(0);
            }
            self->m_284 = f;
            self->m_282 = 0;
            (self->*self->m_284)(0);
        }
    }
    return 1;
}

extern "C" s16 fn_80115DF4(f32, f32);
extern "C" s16 fn_80015CA4(s16*);
extern "C" void fn_8001873C(void*, f32, f32, f32);
extern "C" void fn_80018870(void*, int);
extern "C" int fn_80067A2C(u8* p) {
    s8& state = *(s8*)(p + 0x282);
    s8& kind = *(s8*)(p + 0x240);
    Vec& scale = *(Vec*)(p + 0x144);
    if (state == 0) {
        *(s16*)(p + 0x290) = 180;
        state++;
    } else if (state != -1) {
        scale.x += *(f32*)(p + 0x27c);
        if (scale.x > *(f32*)(p + 0x278))
            scale.x = *(f32*)(p + 0x278);
        scale.y = scale.z = scale.x;
        if (kind == 7) {
            *(s16*)(p + 0x13c) += 0x800;
        } else if (kind != 6 && kind != 8) {
            s16 angle = fn_80115DF4(*(f32*)(p + 0x230), *(f32*)(p + 0x154));
            void** table = lbl_802BF814;
            *(s16*)(p + 0x13c) = *(s16*)((u8*)table + (kind % 9) * 8 + 0x10) + angle;
        }
        if (fn_80015CA4((s16*)(p + 0x290))) {
            fn_8001873C(p, *(f32*)(p + 0x26c), *(f32*)(p + 0x270), *(f32*)(p + 0x274));
            fn_80018870(p, 0);
        } else {
            fn_80017FCC(p);
        }
    }
    return 1;
}

extern "C" void fn_80067B74(u8* p) {
    s32 t = (s8)p[0x240];

    if (t == 5) {
        fn_8000D6F4(*(void**)(p + 0x258));
        fn_8000D6F4(*(void**)(p + 0x250));
    } else if (t == 6) {
        fn_8000D6F4(*(void**)(p + 0x250));
    } else if (t == 7) {
        fn_8000D6F4(*(void**)(p + 0x25c));
    }
}

extern "C" void fn_80066D24(void);
extern "C" void fn_80067BE4(void) {
    fn_80066D24();
}

extern "C" BOOL fn_80067C04(u8* p) {
    void* obj = *(void**)(p + 0x260);
    if (obj != nullptr) {
        *(u32*)((u8*)obj + 0xf4) |= 1;
        *(s32*)((u8*)obj + 0x24) = 1;
        *(void**)(p + 0x260) = nullptr;
    }
    obj = *(void**)(p + 0x264);
    if (obj != nullptr) {
        *(u32*)((u8*)obj + 0xf4) |= 1;
        *(s32*)((u8*)obj + 0x24) = 1;
        *(void**)(p + 0x264) = nullptr;
    }
    return TRUE;
}

extern "C" int fn_80067564(u8* p);
extern "C" int fn_80067C54(u8* p) {
    return fn_80067564(p);
}

extern "C" void mDoExt_brkAnm_entry(void* anm, void* modelData, f32 frame);
extern "C" void mDoExt_bpkAnm_entry(void* anm, void* modelData, f32 frame);
extern "C" void mDoExt_btkAnm_entry(void* anm, void* modelData, f32 frame);
extern "C" int fn_80067C74(u8* p) {
    if (*(s8*)(p + 0x240) == 8) {
        fn_80041268(*(void**)(p + 0x24c), p + 0x180, 0);
    }
    s8 type = *(s8*)(p + 0x240);
    if (type == 0) {
        mDoExt_brkAnm_entry(*(void**)(p + 0x258), *(u8**)(*(u8**)(p + 0x24c) + 4) + 0x58, *(f32*)(p + 0x268));
        fn_8000EBB8(*(void**)(p + 0x24c));
    } else if (type == 5) {
        u8* modelData = *(u8**)(*(u8**)(p + 0x24c) + 4);
        u8* brk = *(u8**)(p + 0x258);
        mDoExt_brkAnm_entry(brk, modelData + 0x58, *(f32*)(*(u8**)(brk + 4) + 0x10));
        mDoExt_bpkAnm_entry(*(void**)(p + 0x254), modelData + 0x58, *(f32*)(p + 0x268));
        u8* btp = *(u8**)(p + 0x250);
        fn_8000EB8C(btp, modelData, *(f32*)(*(u8**)(btp + 4) + 0x10));
        fn_8000EBB8(*(void**)(p + 0x24c));
    } else if (type == 6) {
        u8* modelData = *(u8**)(*(u8**)(p + 0x24c) + 4);
        mDoExt_brkAnm_entry(*(void**)(p + 0x258), modelData + 0x58, *(f32*)(p + 0x268));
        u8* btp = *(u8**)(p + 0x250);
        fn_8000EB8C(btp, modelData, *(f32*)(*(u8**)(btp + 4) + 0x10));
        fn_8000EBB8(*(void**)(p + 0x24c));
    } else if (type == 7) {
        u8* modelData = *(u8**)(*(u8**)(p + 0x24c) + 4);
        u8* btk = *(u8**)(p + 0x25c);
        mDoExt_btkAnm_entry(btk, modelData + 0x58, *(f32*)(*(u8**)(btk + 4) + 0x10));
        mDoExt_brkAnm_entry(*(void**)(p + 0x258), modelData + 0x58, *(f32*)(p + 0x268));
        fn_8000EBB8(*(void**)(p + 0x24c));
    } else {
        fn_8000EBB8(*(void**)(p + 0x24c));
    }
    return 1;
}

extern "C" BOOL fn_80067DD4(void);
extern "C" BOOL fn_80067DD4(void)
{
    return TRUE;
}

extern void* lbl_8027FCA8[];
extern "C" void* fn_80067DDC(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027FCA8;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F6DC;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern void* lbl_8027FCD0[];
extern "C" void* fn_80067E38(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027FCD0;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F6DC;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" u16 fn_80067E94(u16* p) {
    if (*p != 0) {
        (*p)--;
    }
    return *p;
}

extern "C" f32 fn_80067EB0(f32 a, f32 b) {
    return a + fn_80116064(b);
}

extern "C" void fn_80067EEC(void* p) {
    f32* f = (f32*)p;
    *(void**)p = lbl_80247430;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    f[4] = 1.0f;
    f[5] = 1.0f;
    f[6] = 1.0f;
}

extern "C" void* fn_80067F1C(void* p) {
    f32* f = (f32*)p;
    *(void**)p = lbl_802474F4;
    fn_801E0DB8((u8*)p + 4, fn_80067EEC, fn_8004F19C, 0x1c, 1);
    f[8] = 10.0f;
    f[9] = -5.0f;
    f[10] = 0.5f;
    return p;
}

extern void* lbl_8027FDCC[];
extern "C" void* fn_80067F8C(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8027FDCC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_8027F6DC;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

extern "C" void* fn_800638A4(void* a, void* b, void* c, s32 n);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void* a, const char* file, s32 line, const char* fmt, ...);
extern "C" void fn_80007AB8(const char* file, s32 line, s32 b, ...);
extern "C" void* fn_80011CF4(void* res, s32 a, u32 flags);
extern "C" s32 fn_800680A4(u8* self);
extern "C" void fn_80067FE8(u8* self) {
    fn_800680A4(self);
}

#pragma dont_inline on
extern "C" int fn_80068008(u8* p) {
    if ((*(u32*)(p + 0xf8) & 8) == 0) {
        if (p != nullptr) {
            fn_800175B8(p);
            *(void**)(p + 0x250) = lbl_8027F6DC;
            *(u32*)(p + 0x254) = 0;
            *(void**)(p + 0x250) = lbl_8027FDCC;
            *(u32*)(p + 0x25c) = 0;
        }
        *(u32*)(p + 0xf8) |= 8;
    }
    if ((u8)fn_800183AC(p, (void*)fn_80067FE8, 0)) {
        return fn_80068190(p);
    }
    return 5;
}

extern char lbl_8027FCE0[];
extern char lbl_802FC8E0[8];
extern char lbl_802FC8E8[4];
extern char lbl_802FC8EC[8];
extern "C" s32 fn_800680A4(u8* self) {
    char* str = lbl_8027FCE0;
    void* res = fn_800638A4(lbl_802FC8E0, (void*)0x23, (u8*)lbl_802B7CA0 + 0x2200, 0x40);
    if (res == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0xd5, (const char*)lbl_802FC8E8, str + 0x28);
        fn_80007AB8(str + 0x18, 0xd5, (s32)lbl_802FC8EC);
    }
    *(void**)(self + 0x24c) = fn_80011CF4(res, 0, 0x11020203);
    if (*(void**)(self + 0x24c) == 0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 0xd9, (const char*)lbl_802FC8E8, str + 0x3c);
        fn_80007AB8(str + 0x18, 0xd9, (s32)lbl_802FC8EC);
    }
    return 1;
}

#pragma dont_inline reset

extern "C" void fn_800682B0(u8* p);
extern "C" int fn_80068190(u8* p) {
    *(cXyz*)(p + 0x280) = lbl_802BEDF4;
    *(cXyz*)(p + 0x274) = fn_8008DAA0();
    setAction80068338(p, lbl_8027FD2C);
    fn_800682B0(p);
    *(f32*)((u8*)lbl_802BF814 + 0x398) = *(f32*)(p + 0x100);
    *(f32*)((u8*)lbl_802BF814 + 0x39c) = *(f32*)(p + 0x104);
    *(f32*)((u8*)lbl_802BF814 + 0x3a0) = *(f32*)(p + 0x108);
    *(f32*)((u8*)lbl_802BF814 + 0x3a4) = *(f32*)(p + 0x144);
    *(f32*)((u8*)lbl_802BF814 + 0x3a8) = *(f32*)(p + 0x148);
    *(f32*)((u8*)lbl_802BF814 + 0x3ac) = *(f32*)(p + 0x14c);
    *(void**)(p + 0x264) = g_dPa_control != nullptr
        ? dPa_control_set(g_dPa_control, 1, 0xc2, p + 0x128, p + 0x13c, p + 0x144, 0xff, 0, 0, 0, 0)
        : nullptr;
    return 4;
}

#pragma dont_inline reset

extern "C" void fn_8000C8A4(void* m, s32 a, s32 b, s32 c);
extern "C" void fn_800682B0(u8* p) {
    u8* q = *(u8**)(p + 0x24c);
    *(f32*)(q + 0x18) = *(f32*)(p + 0x144);
    *(f32*)(q + 0x1c) = *(f32*)(p + 0x148);
    *(f32*)(q + 0x20) = *(f32*)(p + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
    fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x24c) + 0x24);
}

extern "C" BOOL fn_80068338(StateObj80068338* self, StateFunc80068338* func, s32 arg) {
    if (self->m_func != *func) {
        if (self->m_func) {
            self->m_state = -1;
            (self->*self->m_func)(arg);
        }
        self->m_func = *func;
        self->m_state = 0;
        (self->*self->m_func)(arg);
    }
    return TRUE;
}

extern "C" BOOL fn_800683EC(char* p) {
    if (p[0x28c] == 0) {
        p[0x28c]++;
    }
    return TRUE;
}

extern u8 lbl_802C01B4[];
extern f32 lbl_802F0BC0[][2];
extern f32 lbl_803003BC;
extern f32 lbl_803003C0;
extern StateFunc80068338 lbl_8027FD44;
extern "C" BOOL fn_80068408(StateObj80068338* self) {
    u8* p = (u8*)self;
    cXyz& pos = *(cXyz*)(p + 0x268);
    cXyz& speed = *(cXyz*)(p + 0x150);
    f32& power = *(f32*)(p + 0x230);
    s16& angle = *(s16*)(p + 0x138);
    if (self->m_state == 0) {
        self->m_state++;
        *(s16*)(p + 0x29c) = 180;
        power = 5.0f + *(f32*)(lbl_802C01B4 + 0x9c);
        speed.z = *(f32*)((u8*)lbl_802BF814 + 0x3b0);
        *(f32*)(p + 0x238) = *(f32*)((u8*)lbl_802BF814 + 0x3b4);
        *(f32*)(p + 0x234) = *(f32*)((u8*)lbl_802BF814 + 0x3b8);
        pos.x = *(f32*)(p + 0x128) - *(f32*)(p + 0x274);
        pos.y = *(f32*)(p + 0x12c) - *(f32*)(p + 0x278);
        pos.z = *(f32*)(p + 0x130) - *(f32*)(p + 0x27c);
        angle = *(s16*)(lbl_802C01B4 + 0x114) - 0x3000;
        fn_8002F358(0x125, 0);
    } else if (self->m_state != -1) {
        *(s16*)(p + 0x140) += 0x800;
        speed.x = power * lbl_802F0BC0[(u16)angle >> 5][0];
        speed.y = power * lbl_802F0BC0[(u16)angle >> 5][1];
        pos.x += speed.x;
        pos.y += speed.y;
        pos.z += speed.z;
        speed.z -= *(f32*)(p + 0x234);
        power -= 0.05f + *(f32*)(lbl_802C01B4 + 0xa0);
        if (power < 0.0f) power = 0.0f;
        *(cXyz*)(p + 0x128) = fn_8011586C(p + 0x274, p + 0x268);
        if (speed.z < 0.0f) {
            changeAction80068338(self, &self->m_func, lbl_8027FD44);
        }
    }
    return TRUE;
}

extern "C" BOOL fn_80068668(u8* p) {
    s8& state = *(s8*)(p + 0x28c);
    cXyz& pos = *(cXyz*)(p + 0x268);
    cXyz& speed = *(cXyz*)(p + 0x150);
    f32& gravity = *(f32*)(p + 0x234);
    if (state == 0) {
        state++;
        f32 height = pos.z;
        f32 vel = 0.0f;
        *(s16*)(p + 0x29c) = 0;
        while (height > 0.0f) {
            height += vel;
            vel -= gravity;
            (*(s16*)(p + 0x29c))++;
        }
        cXyzTmp diff = fn_801158C0(p + 0x280, p + 0x268);
        speed.x = diff.x / *(s16*)(p + 0x29c);
        speed.y = diff.y / *(s16*)(p + 0x29c);
        speed.z = 0.0f;
    } else if (state != -1) {
        if (fn_80015CA4((s16*)(p + 0x29c)) == 0) {
            g_naviRuleFlags |= 4;
            fn_80017FCC(p);
        } else {
            *(s16*)(p + 0x140) += 0x800;
            pos.x += speed.x;
            pos.y += speed.y;
            pos.z += speed.z;
            speed.z -= gravity;
            *(cXyz*)(p + 0x128) = fn_8011586C(p + 0x274, p + 0x268);
        }
    }
    return TRUE;
}

extern "C" int fn_80068008(u8* p);
extern "C" void fn_80068804(u8* p) {
    fn_80068008(p);
}

extern "C" int fn_80068190(u8* p);
extern "C" void fn_80068AD0(void* p);
extern "C" void* fn_8004F154(void* ptr, s16 param_2);
extern void* lbl_802474D0[];
extern f32 lbl_803003D0;
extern f32 lbl_803003D4;
extern f32 lbl_803003D8;
extern f32 lbl_803003DC;
extern f32 lbl_803003E0;
extern f32 lbl_803003E4;
extern "C" BOOL fn_80068824(u8* p) {
    u8* obj = *(u8**)(p + 0x264);
    if (obj != nullptr) {
        *(u32*)(obj + 0xf4) |= 1;
        *(s32*)(obj + 0x24) = 1;
        *(void**)(p + 0x264) = nullptr;
    }
    return TRUE;
}

extern "C" BOOL fn_80068854(u8* p) {
    StateObj80068338* self = (StateObj80068338*)p;
    *(cXyz*)(p + 0x274) = fn_8008DAA0();
    StateFunc80068338* cur = &self->m_func;
    if (!*cur) {
        changeAction80068338(self, cur, lbl_8027FD38);
    }
    (self->**cur)(0);
    fn_800682B0(p);
    return TRUE;
}

extern "C" BOOL fn_800689C4(u8* p) {
    fn_8000EBB8(*(void**)(p + 0x24c));
    u8* obj = *(u8**)(p + 0x264);
    if (obj != nullptr) {
        f32 f0 = *(f32*)(p + 0x128);
        f32 f1 = *(f32*)(p + 0x12c);
        f32 f2 = *(f32*)(p + 0x130);
        f32 f3 = *(f32*)(p + 0x144);
        f32 f4 = *(f32*)(p + 0x148);
        f32 f5 = *(f32*)(p + 0x14c);
        *(f32*)(obj + 0xa4) = f0;
        *(f32*)(obj + 0xa8) = f1;
        *(f32*)(obj + 0xac) = f2;
        obj = *(u8**)(p + 0x264);
        *(f32*)(obj + 0x98) = f3;
        *(f32*)(obj + 0x9c) = f4;
        *(f32*)(obj + 0xa0) = f5;
        *(f32*)(obj + 0xb0) = f3;
        *(f32*)(obj + 0xb4) = f4;
    }
    return TRUE;
}

extern "C" BOOL fn_80068A40(void);
extern "C" BOOL fn_80068A40(void)
{
    return TRUE;
}

extern "C" void* fn_80068A48(void* p) {
    *(void**)p = lbl_802474D0;
    fn_801E0DB8((u8*)p + 4, fn_80068AD0, fn_8004F154, 0x24, 8);
    f32 f3 = lbl_803003D0;
    *(u8*)((u8*)p + 0x13c) = 0;
    f32* f = (f32*)p;
    f32 f2 = lbl_803003D4;
    f[0x49] = f3;
    f32 f1 = lbl_803003D8;
    f[0x4a] = f3;
    f32 f0 = lbl_803003DC;
    f[0x4b] = f3;
    f[0x4c] = f2;
    f[0x4d] = f1;
    f[0x4e] = f0;
    return p;
}

extern f32 lbl_803003E0;
extern f32 lbl_803003E4;
extern "C" void fn_80068AD0(void* p) {
    f32* f = (f32*)p;
    *(void**)p = lbl_8024745C;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    f[4] = 1.0f;
    f[5] = 1.0f;
    f[6] = 1.0f;
    *(s16*)((u8*)p + 0x20) = 100;
    f[7] = 0.0f;
}

extern "C" int fn_80068B30(u8*);
extern "C" int fn_80068B10(u8* self) {
    return fn_80068B30(self);
}

extern char lbl_8027FE48[];
extern s32 lbl_802FC918;
extern char lbl_802FC91C;
extern f32 lbl_803003E8;
extern "C" void* fn_80010334(void*, void*, f32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
#pragma push
#pragma opt_lifetimes off
#pragma dont_inline on
#pragma use_lmw_stmw off
extern "C" int fn_80068B30(u8* self) {
    char* str = lbl_8027FE48;
    void* model;
    char* ctrl = (char*)lbl_802B7CA0 + 0x2200;
    void* res = fn_800638A4(&lbl_802FC910, (void*)8, ctrl, 64);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 219, (const char*)&lbl_802FC918, str + 0x28);
        OSPanic(str + 0x18, 219, &lbl_802FC91C);
    }
    model = ::operator new(0x40);
    if (model) {
        model = fn_80010334(model, res, lbl_803003E8, 0, 0, (u32)fn_800638A4(&lbl_802FC910, (void*)4, ctrl, 64), 2, 0, -1, 1, 0, 0, 0x11020022);
    }
    *(void**)(self + 0x24c) = model;
    if (!*(void**)(self + 0x24c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 233, (const char*)&lbl_802FC918, str + 0x3c);
        OSPanic(str + 0x18, 233, &lbl_802FC91C);
    }
    if (!*(void**)(*(u8**)(self + 0x24c) + 4)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x18, 234, (const char*)&lbl_802FC918, str + 0x48);
        OSPanic(str + 0x18, 234, &lbl_802FC91C);
    }
    return 1;
}

#pragma push
#pragma fp_contract off
#pragma opt_common_subs off
extern "C" s32 fn_80069390(u8* p) {
    extern s32 fn_80069CF4(s32, s32);
    extern const f32 lbl_801F99D8[], lbl_803003EC[2], lbl_803003F4, lbl_803003F8, lbl_803003FC;
    extern u8 lbl_802BF110[];
    extern Unk8027FC14 lbl_8027FEE8;
    s8& state = *(s8*)(p+0x260);
    if (!state) {
        s32 slot = *(s32*)(p+0x250) % 8;
        *(f32*)(p+0x230) = *(f32*)((u8*)(lbl_802BF814 + slot*9) + 0x270);
        s32 idx = *(s32*)((u8*)lbl_802BB0FC + 0x424);
        *(f32*)(p+0x12c) = lbl_801F99D8[idx] + lbl_803003F4 * fn_80067EB0(0.0f, lbl_803003F8);
        if (*(f32*)(p+0x130) < lbl_803003FC) {
            f32 delta = lbl_803003F8 * fn_80067EB0(0.0f, *(f32*)((u8*)lbl_802BF814+0x384));
            *(f32*)(p+0x130) = *(f32*)(p+0x108) + delta;
        }
        *(f32*)(p+0x128) = lbl_803003EC[fn_80069CF4(0,20)&1];
        *(s16*)(p+0x136) = fn_80115DF4(*(f32*)(p+0x100)-*(f32*)(p+0x128), *(f32*)(p+0x108)-*(f32*)(p+0x130));
        *(s16*)(p+0x13e) = *(s16*)(p+0x136);
        *(s16*)(p+0x138) = 0;
        *(s16*)(p+0x140) = 0;
        state++;
    } else if (state != -1) {
        if (!lbl_802BF110[0]) {
            if (!(*(u32*)(p+0xf8) & 4)) {
                StateFunc_80067840 next = *(StateFunc_80067840*)&lbl_8027FEE8;
                if (fn_801E10A0((p+0x264), &next)) {
                    if (fn_801E1070((p+0x264))) {
                        state = -1;
                        (((StateObj_80067840*)p)->*(*(StateFunc_80067840*)(p+0x264)))(0);
                    }
                    *(StateFunc_80067840*)(p+0x264) = next;
                    state = 0;
                    (((StateObj_80067840*)p)->*(*(StateFunc_80067840*)(p+0x264)))(0);
                }
            }
        } else {
            s32 slot = *(s32*)(p+0x250) % 8;
        *(f32*)(p+0x230) = *(f32*)((u8*)(lbl_802BF814 + slot*9) + 0x270);
            s32 idx = *(s32*)((u8*)lbl_802BB0FC + 0x424);
            *(f32*)(p+0x12c) = lbl_801F99D8[idx] + lbl_803003F4 * fn_80067EB0(0.0f, lbl_803003F8);
            if (*(f32*)(p+0x130) < lbl_803003FC) {
                f32 delta = lbl_803003F8 * fn_80067EB0(0.0f, *(f32*)((u8*)lbl_802BF814+0x384));
                *(f32*)(p+0x130) = *(f32*)(p+0x108) + delta;
            }
            *(f32*)(p+0x128) = lbl_803003EC[fn_80069CF4(0,20)&1];
            *(s16*)(p+0x136) = fn_80115DF4(*(f32*)(p+0x100)-*(f32*)(p+0x128), *(f32*)(p+0x108)-*(f32*)(p+0x130));
            *(s16*)(p+0x13e) = *(s16*)(p+0x136);
            *(s16*)(p+0x138) = 0;
            *(s16*)(p+0x140) = 0;
        }
    }
    return 1;
}
#pragma pop

#pragma pop

extern "C" void fn_80069680(u8* p, s32 param_2) {
    s32 v = fn_801E2F8C(param_2);
    if (v > 0x8000) {
        s32 adj = param_2 - 0x10000;
        if (param_2 < 0) {
            adj = param_2 + 0x10000;
        }
        param_2 = adj;
    }
    v = fn_801E2F8C(param_2);
    if (v > 0x2000) {
        s16 r = -0x2000;
        if (param_2 < 0) {
            r = 0x2000;
        }
        *(s16*)(p + 0x138) = r;
    } else {
        *(s16*)(p + 0x138) = -param_2;
    }
}

extern "C" s32 fn_80069CF4(s32, s32);
extern s16 lbl_801F99C8[];
extern "C" int fn_80069710(u8* p) {
    int phase = fn_80020EA4(p + 0x244, &lbl_802FC910);
    if (phase == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_80068B10, (void*)0xfa0)) {
            *(s32*)(p + 0x250) = lbl_802FF170;
            lbl_802FF170++;
            *(u8**)(p + 0x15c) = *(u8**)(*(u8**)(p + 0x24c) + 4) + 0x24;
            *(s16*)(p + 0x136) = lbl_801F99C8[fn_80069CF4(0, 7)];
            *(s16*)(p + 0x13e) = *(s16*)(p + 0x136);
            u8* model = *(u8**)(*(u8**)(p + 0x24c) + 4);
            *(f32*)(model + 0x18) = *(f32*)(p + 0x144);
            *(f32*)(model + 0x1c) = *(f32*)(p + 0x148);
            *(f32*)(model + 0x20) = *(f32*)(p + 0x14c);
            fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
            fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
            fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x24c) + 4) + 0x24);
            *(f32*)((u8*)lbl_802BF814 + 0x374) = *(f32*)(p + 0x100);
            *(f32*)((u8*)lbl_802BF814 + 0x378) = *(f32*)(p + 0x104);
            *(f32*)((u8*)lbl_802BF814 + 0x37c) = *(f32*)(p + 0x108);
            Vec* pos = (Vec*)((u8*)lbl_802BF814 + (*(s32*)(p + 0x250) % 8) * 0x24 + 0x258);
            pos->x = *(f32*)(p + 0x100);
            pos->y = *(f32*)(p + 0x104);
            pos->z = *(f32*)(p + 0x108);
            Vec* scale = (Vec*)((u8*)lbl_802BF814 + (*(s32*)(p + 0x250) % 8) * 0x24 + 0x264);
            scale->x = *(f32*)(p + 0x144);
            scale->y = *(f32*)(p + 0x148);
            scale->z = *(f32*)(p + 0x14c);
            return 4;
        }
        return 5;
    }
    return phase;
}

extern "C" int fn_800698DC(void) {
    fn_800636F4((s32)&lbl_802FC910, (u8*)lbl_802B7CA0 + 0x2200, 0x40);
    if (lbl_802FF170 != 0) {
        lbl_802FF170--;
    }
    return 1;
}

extern "C" s16 fn_80116708(s16*, s16, s16, s16, s16);
extern "C" BOOL fn_80069928(u8* p) {
    StateObj80069928* self = (StateObj80069928*)p;
    Vec* scale = (Vec*)((u8*)lbl_802BF814 + 0x264 + (*(int*)(p + 0x250) % 8) * 0x24);
    *(cXyz*)(p + 0x144) = *(cXyz*)scale;
    p[0x261] = fn_80010C6C(*(void**)(p + 0x24c), 0, 0, 0);
    if ((*(f32**)(p + 0x24c))[6] < 0.0f) {
        if (*(f32*)(p + 0x258) < (*(f32**)(p + 0x24c))[7]) p[0x261] = 1;
    } else if (*(f32*)(p + 0x258) > (*(f32**)(p + 0x24c))[7]) {
        p[0x261] = 1;
    }
    *(f32*)(p + 0x258) = (*(f32**)(p + 0x24c))[7];
    fn_80018870(p, 0);
    StateFunc80069928* cur = &self->m_func;
    if (!*cur) {
        changeAction80069928(self, cur, lbl_8027FED0);
    }
    (self->**cur)(0);
    s16* angle = (s16*)(p + 0x140);
    fn_80116708(angle, *(s16*)(p + 0x138), 10, 0x1000, 0x100);
    *(s16*)(p + 0x13e) = *(s16*)(p + 0x136);
    u8* model = *(u8**)(*(u8**)(p + 0x24c) + 4);
    *(cXyz*)(model + 0x18) = *(cXyz*)(p + 0x144);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
    fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *angle);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x24c) + 4) + 0x24);
    return TRUE;
}

extern "C" BOOL fn_80069BE4(void);
extern "C" BOOL fn_80069BE4(void)
{
    return TRUE;
}

extern "C" void fn_80069BEC(void) {
    Vec pos, scale;
    pos.x = 0.0f;
    pos.y = 600.0f;
    pos.z = -5000.0f;
    scale.x = 2.5f;
    scale.y = 2.5f;
    scale.z = 2.5f;
    fn_80017FEC(0x15, 0, &pos, 0, &scale, -1, 0);
    pos.x = 0.0f;
    pos.y = 300.0f;
    pos.z = -5000.0f;
    fn_80017FEC(0x15, 0, &pos, 0, &scale, -1, 0);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = -5000.0f;
    fn_80017FEC(0x15, 0, &pos, 0, &scale, -1, 0);
    pos.x = 0.0f;
    pos.y = -300.0f;
    pos.z = -5000.0f;
    fn_80017FEC(0x15, 0, &pos, 0, &scale, -1, 0);
}

extern "C" int fn_80069EA4(u8*);
extern "C" void fn_80069DC0(u8* p) {
    fn_80069EA4(p);
}

#pragma dont_inline on
extern "C" int fn_80069DE0(u8* p) {
    int iVar1 = fn_80020EA4(p + 0x244, (void*)&lbl_802FC930);
    if (iVar1 == 4) {
        if ((*(u32*)(p + 0xf8) & 8) == 0) {
            if (p != nullptr) {
                fn_800175B8(p);
                *(void**)(p + 0x250) = lbl_8027F6DC;
                *(u32*)(p + 0x254) = 0;
                *(void**)(p + 0x250) = lbl_8027FB48;
                *(u32*)(p + 0x258) = 0;
                *(void**)(p + 0x260) = lbl_8027F6DC;
                *(u32*)(p + 0x264) = 0;
                *(void**)(p + 0x260) = lbl_8027FB48;
                *(u32*)(p + 0x268) = 0;
            }
            *(u32*)(p + 0xf8) |= 8;
        }
        if ((u8)fn_800183AC(p, (void*)fn_80069DC0, (void*)0x4200)) {
            iVar1 = fn_8006A1D0(p);
        } else {
            iVar1 = 5;
        }
    }
    return iVar1;
}

extern char lbl_8027FFA8[ ];
extern char lbl_802FC938, lbl_802FC93C;
extern "C" int fn_8000DABC(void* p, u8*, void*, s32, s32, s32, s32, f32);
extern char lbl_802FC944;
extern f32 lbl_8030041C;
extern "C" int fn_8006A72C(void*, void*, u8*, void*, s32, s32, s32, s32, f32);
extern "C" int fn_80069EA4(u8* p) {
    char* str = lbl_8027FFA8;
    char* ctrl = (char*)lbl_802B7CA0 + 0x2200;
    void* model;
    void* res = fn_800638A4(&lbl_802FC930, (void*)11, ctrl, 64);
    if (!res) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 255, (const char*)&lbl_802FC938, str + 124);
        OSPanic(str + 0x6c, 255, &lbl_802FC93C);
    }
    model = ::operator new(0x40);
    if (model) {
        void* anim = fn_800638A4(&lbl_802FC930, (void*)7, ctrl, 64);
        model = fn_80010334(model, res, 1.0f, 0, 0, (u32)anim, 0, 0, -1, 1, 0, 0, 0x11020022);
    }
    *(void**)(p + 0x24c) = model;
    if (!*(void**)(p + 0x24c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 269, (const char*)&lbl_802FC938, str + 144);
        OSPanic(str + 0x6c, 269, &lbl_802FC93C);
    }
    if (!*(void**)(*(u8**)(p + 0x24c) + 4)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 270, (const char*)&lbl_802FC938, str + 156);
        OSPanic(str + 0x6c, 270, &lbl_802FC93C);
    }
    if (!fn_8006A72C(p, p + 0x250, (u8*)res, (void*)15, 1, 2, 0, -1, lbl_80300418)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 279, (const char*)&lbl_802FC938, &lbl_802FC944);
        OSPanic(str + 0x6c, 279, &lbl_802FC93C);
    }
    void* anm;
    void* data = fn_800638A4(&lbl_802FC930, (void*)10, ctrl, 64);
    if (!data) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 285, (const char*)&lbl_802FC938, str + 124);
        OSPanic(str + 0x6c, 285, &lbl_802FC93C);
    }
    *(void**)(p + 0x25c) = fn_80011CF4(data, 0, 0x11020203);
    if (!*(void**)(p + 0x25c)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 287, (const char*)&lbl_802FC938, str + 180);
        OSPanic(str + 0x6c, 287, &lbl_802FC93C);
    }
    anm = fn_800638A4(&lbl_802FC930, (void*)14, ctrl, 64);
    if (!anm) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 291, (const char*)&lbl_802FC938, str + 204);
        OSPanic(str + 0x6c, 291, &lbl_802FC93C);
    }
    if (!fn_8000DABC(p + 0x260, (u8*)data + 0x58, anm, 1, 2, 0, -1, 1.0f)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 293, (const char*)&lbl_802FC938, &lbl_802FC944);
        OSPanic(str + 0x6c, 293, &lbl_802FC93C);
    }
    return 1;
}

extern "C" void fn_8006A490(void* p);
extern "C" void fn_80010DF0(void* p);
extern "C" int fn_8006A5D0(void* param_1, int param_2);
extern f32 lbl_801F9A48[];
extern s32 lbl_802FF178;
extern "C" int fn_8006A1D0(u8* p) {
    f32* v = (f32*)((u8*)lbl_801F9A48 + *(s32*)((u8*)lbl_802BB0FC + 0x424) * 12);
    f32 x = v[0];
    f32 y = v[1];
    *(f32*)(p + 0x144) = x;
    f32 z = v[2];
    *(f32*)(p + 0x148) = y;
    *(f32*)(p + 0x14c) = z;
    lbl_802FF178 = 0;
    fn_8006A490(p);
    u8* g = (u8*)lbl_802BF814;
    *(f32*)(g + 0x21c) = *(f32*)(p + 0x100);
    *(f32*)(g + 0x220) = *(f32*)(p + 0x104);
    *(f32*)(g + 0x224) = *(f32*)(p + 0x108);
    *(f32*)(g + 0x228) = *(f32*)(p + 0x144);
    *(f32*)(g + 0x22c) = *(f32*)(p + 0x148);
    *(f32*)(g + 0x230) = *(f32*)(p + 0x14c);
    lbl_802FF17C = 0;
    fn_8006A5D0(p, 3);
    fn_80010DF0(*(void**)(p + 0x24c));
    p[0x27f] = 0;
    p[0x27e] = 0;
    return 4;
}

extern cXyz lbl_801F99E8[][4];
extern int lbl_802FF1D0;
extern "C" u8 fn_8006B030(u8*);
extern "C" void fn_8006A668(u8*);
extern "C" void fn_8006A924(StateObj8006A924*, s32);
extern "C" int fn_8006A29C(u8* __restrict p) {
    u8* table = (u8*)lbl_801F99E8;
    fn_8006B030(p + 0x27E);
    int mode = *(int*)((u8*)lbl_802BB0FC + 0xF4);
    if (mode == 83) {
        p[0x27F] = 0;
        p[0x27E] = 0x41;
    } else if (mode == 82) {
        p[0x27F] = 1;
        p[0x27E] = 0x41;
    } else if (mode == 81) {
        p[0x27F] = 2;
        p[0x27E] = 0x41;
    } else if (mode == 80) {
        p[0x27F] = 3;
        p[0x27E] = 0x41;
    } else if (mode == 79) {
        p[0x27F] = 4;
        p[0x27E] = 0x41;
    } else if (mode == 5) {
        p[0x27F] = 5;
        p[0x27E] = 0x41;
    }
    int i = *(int*)((u8*)lbl_802BB0FC + 0x424);
    cXyz& base = *(cXyz*)((u8*)lbl_802BF814 + 0x21C);
    if (lbl_802FF1D0) {
        const cXyz& offset = ((cXyz (*)[4])table)[1][i];
        cXyz& pos = *(cXyz*)(p + 0x128);
        cXyz& rot = *(cXyz*)(p + 0x144);
        const cXyz& angle = ((cXyz (*)[4])table)[3][i];
        f32 x = base.x + offset.x;
        f32 y = base.y + offset.y;
        f32 z = base.z + offset.z;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        x = angle.x;
        y = angle.y;
        z = angle.z;
        rot.x = x;
        rot.y = y;
        rot.z = z;
    } else {
        const cXyz& offset = ((cXyz (*)[4])table)[0][i];
        cXyz& pos = *(cXyz*)(p + 0x128);
        cXyz& rot = *(cXyz*)(p + 0x144);
        const cXyz& angle = ((cXyz (*)[4])table)[2][i];
        f32 x = base.x + offset.x;
        f32 y = base.y + offset.y;
        f32 z = base.z + offset.z;
        pos.x = x;
        pos.y = y;
        pos.z = z;
        x = angle.x;
        y = angle.y;
        z = angle.z;
        rot.x = x;
        rot.y = y;
        rot.z = z;
    }
    fn_8006A668(p);
    fn_8006A924((StateObj8006A924*)p, 0);
    fn_8006A490(p);
    return 1;
}

#pragma dont_inline reset

extern "C" void fn_8006A490(void* self) {
    u8* p = (u8*)self;
    u8* model = *(u8**)(*(u8**)(p + 0x24c) + 4);
    *(f32*)(model + 0x18) = *(f32*)(p + 0x144);
    *(f32*)(model + 0x1c) = *(f32*)(p + 0x148);
    *(f32*)(model + 0x20) = *(f32*)(p + 0x14c);
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), *(f32*)(p + 0x12c), *(f32*)(p + 0x130));
    fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x24c) + 4) + 0x24);
    if (lbl_802FF17D == 0) {
        cXyz* scale = &lbl_802C2DCC;
        scale->x = 1.5f;
        scale->y = 1.5f;
        scale->z = 1.5f;
        __register_global_object(scale, (void*)fn_8000CEC4, lbl_802C2DC0);
        lbl_802FF17D = 1;
    }
    *(cXyz*)(*(u8**)(p + 0x25c) + 0x18) = lbl_802C2DCC;
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), 26.0f + *(f32*)(p + 0x12c), 5.0f + *(f32*)(p + 0x130));
    fn_8000C950(g_mDoMtx_stack_now, *(s16*)(p + 0x13c), *(s16*)(p + 0x13e), *(s16*)(p + 0x140));
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(p + 0x25c) + 0x24);
}

#pragma dont_inline reset

extern "C" int fn_8006A5D0(void* param_1, int param_2) {
    u8* p = (u8*)param_1;
    if (*(s32*)(p + 0x26c) != param_2) {
        *(s32*)(p + 0x26c) = param_2;
        u8* data = (u8*)lbl_80280080 + param_2 * 0x14;
        f32 x = *(f32*)(data + 0x4);
        f32 y = *(f32*)(data + 0x8);
        *(u16*)(p + 0x278) = *(u16*)(data + 0x0);
        s32 idx = *(u16*)(p + 0x278);
        p[0x27d] = 0;
        u16 id = lbl_802FC94C[idx];
        dNpc_setAnm(*(void**)(p + 0x24c), (void*)&lbl_802FC930, id, *(u16*)(data + 0x2), x, y, *(f32*)(data + 0xc), *(f32*)(data + 0x10));
        *(f32*)(p + 0x274) = *(f32*)(*(u8**)(p + 0x24c) + 0x1c);
    }
    return 0;
}

extern "C" void fn_8006A668(u8* param_1) {
    if (*(s32*)((u8*)lbl_802BB0FC + 0x46c) & 1) {
        fn_8006A814(param_1, 1);
    } else {
        fn_8006A814(param_1, 0);
    }
    *(u8*)(param_1 + 0x27d) = fn_80010C6C(*(void**)(param_1 + 0x24c), 0, 0, 0);
    if (*(f32*)(*(u8**)(param_1 + 0x24c) + 0x18) < lbl_80300418) {
        if (*(f32*)(param_1 + 0x274) < *(f32*)(*(u8**)(param_1 + 0x24c) + 0x1c)) {
            *(u8*)(param_1 + 0x27d) = 1;
        }
    } else if (*(f32*)(param_1 + 0x274) > *(f32*)(*(u8**)(param_1 + 0x24c) + 0x1c)) {
        *(u8*)(param_1 + 0x27d) = 1;
    }
    *(f32*)(param_1 + 0x274) = *(f32*)(*(u8**)(param_1 + 0x24c) + 0x1c);
    fn_8000D6F4(param_1 + 0x250);
}

extern "C" void* fn_800638A4(void* a, void* b, void* c, s32 n);
extern "C" void* JUTAssertion_getSDevice(void);
extern "C" void JUTAssertion_showAssert_f(void* a, const char* file, s32 line, const char* fmt, ...);
extern "C" void fn_80007AB8(const char* file, s32 line, s32 b, ...);
extern "C" int fn_8000DABC(void* a, u8* b, void* c, s32 d, s32 e, s32 f, s32 g, f32 h);
extern char lbl_80280014[];
extern char lbl_80280074[];
extern char lbl_802FC938;
extern char lbl_802FC93C;
#pragma push
#pragma use_lmw_stmw off
// fn_800638A4 is in another file of the original (d_resorce.cpp), so it isn't inlined here.
#pragma dont_inline on
extern "C" int fn_8006A72C(void* param_1, void* param_2, u8* param_3, void* param_4, s32 param_5, s32 param_6, s32 param_7, s32 param_8, f32 param_9) {
    void* r = fn_800638A4(&lbl_802FC930, param_4, (u8*)lbl_802B7CA0 + 0x2200, 0x40);
    if (r == 0) {
        void* uVar2 = JUTAssertion_getSDevice();
        JUTAssertion_showAssert_f(uVar2, lbl_80280014, 0x26c, (const char*)&lbl_802FC938, lbl_80280074);
        fn_80007AB8(lbl_80280014, 0x26c, (s32)&lbl_802FC93C);
    }
    if (fn_8000DABC(param_2, param_3 + 0x58, r, param_5, param_6, param_7, param_8, param_9) == 0) {
        return false;
    }
    return true;
}

extern char lbl_8027FFA8[];
extern u16 lbl_802FC954[4];
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" int fn_8000DABC(void*, u8*, void*, s32, s32, s32, s32, f32);
extern "C" int fn_8006A814(void* self, s32 mode) {
    u8* p = (u8*)self;
    char* str = lbl_8027FFA8;
    if (*(s32*)(p + 0x270) != mode) {
        *(s32*)(p + 0x270) = mode;
        char* table = (char*)&str[0x13c];
        char* entry = table + (u32)mode * 12;
        void* res;
        u16 type;
        s16 start, end;
        f32 speed = *(f32*)(entry + 4);
        *(u16*)(p + 0x27a) = *(u16*)entry;
        end = *(s16*)(entry + 10);
        start = *(s16*)(entry + 8);
        type = *(u16*)(entry + 2);
        u8* model = *(u8**)(*(u8**)(*(u8**)(p + 0x24c) + 4) + 4);
        res = fn_800638A4(&lbl_802FC930, (void*)lbl_802FC954[*(u16*)(p + 0x27a)], (u8*)lbl_802B7CA0 + 0x2200, 0x40);
        if (!res) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0x6c, 0x26c, (const char*)&lbl_802FC938, str + 0xcc);
            OSPanic(str + 0x6c, 0x26c, &lbl_802FC93C);
        }
        fn_8000DABC(p + 0x250, model + 0x58, res, 1, type, start, end, speed);
    }
    return 0;
}

#pragma dont_inline reset

extern "C" void fn_8006A924(StateObj8006A924* self, s32 param) {
    if (!self->m_func) {
        StateFunc8006A924 f = lbl_802800FC;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_27c = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_27c = 0;
            (self->*self->m_func)(0);
        }
    }
    (self->*self->m_func)(param);
}

extern StateFunc8006A924 lbl_80280108;
extern StateFunc8006A924 lbl_80280114;
extern "C" s32 fn_8006AA10(StateObj8006A924* self) {
    if (self->m_27c == 0) {
        self->m_27c++;
    } else if (self->m_27c != -1 && (lbl_802FF178 & 3)) {
        if (lbl_802FF178 & 1) {
            if (lbl_802FF17C != 1) {
                StateFunc8006A924 f = lbl_80280108;
                if (self->m_func != f) {
                    if (self->m_func) {
                        self->m_27c = -1;
                        (self->*self->m_func)(0);
                    }
                    self->m_func = f;
                    self->m_27c = 0;
                    (self->*self->m_func)(0);
                }
            }
        } else if ((lbl_802FF178 & 2) && lbl_802FF17C == 1) {
            StateFunc8006A924 f = lbl_80280114;
            if (self->m_func != f) {
                if (self->m_func) {
                    self->m_27c = -1;
                    (self->*self->m_func)(0);
                }
                self->m_func = f;
                self->m_27c = 0;
                (self->*self->m_func)(0);
            }
        }
    }
    return 1;
}

extern StateFunc8006A924 lbl_80280130;
extern "C" BOOL fn_8006ABC0(StateObj8006A924* self) {
    if (!self->m_27c) {
        self->m_27c++;
        u8* p = (u8*)self;
        if (*(s32*)(p + 0x26c) != 0) {
            u16* ids = lbl_802FC94C;
            *(s32*)(p + 0x26c) = 0;
            u8* data = (u8*)lbl_80280080;
            f32 x = *(f32*)(data + 0x4);
            f32 y = *(f32*)(data + 0x8);
            *(u16*)(p + 0x278) = *(u16*)(data + 0x0);
            ids += *(u16*)(p + 0x278);
            p[0x27d] = 0;
            u16 id = *ids;
            dNpc_setAnm(*(void**)(p + 0x24c), (void*)&lbl_802FC930, id, *(u16*)(data + 0x2), x, y, *(f32*)(data + 0xc), *(f32*)(data + 0x10));
            *(f32*)(p + 0x274) = *(f32*)(*(u8**)(p + 0x24c) + 0x1c);
        }
        lbl_802FF178 &= ~1;
        lbl_802FF17C = 1;
    } else if (self->m_27c != -1 && *(s8*)((u8*)self + 0x27d)) {
        fn_8006A5D0(self, 4);
        StateFunc8006A924 f = lbl_80280130;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_27c = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_27c = 0;
            (self->*self->m_func)(0);
        }
    }
    return TRUE;
}

extern StateFunc8006A924 lbl_8028013C;
extern "C" BOOL fn_8006AD90(StateObj8006A924* self) {
    u8* p = (u8*)self;
    if (!self->m_27c) {
        self->m_27c++;
        if (*(s32*)(p + 0x26c) != 1) {
            *(s32*)(p + 0x26c) = 1;
            u16* data = lbl_80280080;
            f32 x = *(f32*)(data + 12);
            f32 y = *(f32*)(data + 14);
            *(u16*)(p + 0x278) = data[10];
            s32 idx = *(u16*)(p + 0x278);
            p[0x27d] = 0;
            dNpc_setAnm(*(void**)(p + 0x24c), (void*)&lbl_802FC930, lbl_802FC94C[idx], data[11], x, y, *(f32*)(data + 16), *(f32*)(data + 18));
            *(f32*)(p + 0x274) = *(f32*)(*(u8**)(p + 0x24c) + 0x1c);
        }
        lbl_802FF178 &= ~2;
    } else if (self->m_27c == -1) {
        lbl_802FF17C = 0;
    } else if (*(s8*)(p + 0x27d)) {
        StateFunc8006A924 f = lbl_8028013C;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_27c = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_27c = 0;
            (self->*self->m_func)(0);
        }
    }
    return TRUE;
}

#pragma pop
extern "C" int fn_80069DE0(u8* p);
extern "C" void fn_8006AF00(u8* p) {
    fn_80069DE0(p);
}

extern "C" int fn_8006AF20(void) {
    fn_800636F4((s32)&lbl_802FC930, (u8*)lbl_802B7CA0 + 0x2200, 0x40);
    return 1;
}

extern "C" int fn_8006A29C(u8*);
extern "C" void fn_8006AF58(u8* p) {
    fn_8006A29C(p);
}

extern "C" int fn_8006AF78(void* param_1) {
    if (lbl_802FF17C == 1) {
        void* p_24c = *(void**)((u8*)param_1 + 0x24c);
        void* p2 = *(void**)((u8*)p_24c + 4);
        void* p3 = *(void**)((u8*)p2 + 4);
        f32 f0 = *(f32*)((u8*)*(void**)((u8*)param_1 + 0x254) + 0x10);
        int i0 = (int)f0;
        fn_8000DDAC((void*)((u8*)param_1 + 0x250), (void*)((u8*)p3 + 0x58), i0);
        mDoExt_McaMorf_updateDL(*(void**)((u8*)param_1 + 0x24c));
        
        void* p_24c_2 = *(void**)((u8*)param_1 + 0x24c);
        p2 = *(void**)((u8*)p_24c_2 + 4);
        p3 = *(void**)((u8*)p2 + 4);
        void* p6 = *(void**)((u8*)param_1 + 0x258);
        fn_801AFE98((void*)((u8*)p3 + 0x58), p6);
        
        if (*(u8*)((u8*)param_1 + 0x27e) != 0) {
            void* p7 = *(void**)((u8*)param_1 + 0x25c);
            void* p8 = *(void**)((u8*)p7 + 4);
            u8 p9 = *(u8*)((u8*)param_1 + 0x27f);
            fn_8000DDAC((void*)((u8*)param_1 + 0x260), (void*)((u8*)p8 + 0x58), (s32)p9);
            fn_8000EBB8(*(void**)((u8*)param_1 + 0x25c));
        }
    }
    return 1;
}

extern "C" BOOL fn_8006B028(void);
extern "C" BOOL fn_8006B028(void)
{
    return TRUE;
}

extern "C" u8 fn_8006B030(u8* param_1) {
    u8 val = *param_1;
    if (val != 0) {
        val = val - 1;
        *param_1 = val;
    }
    return *param_1;
}

extern u8 lbl_80247484[];
extern f32 lbl_80300438;
extern f32 lbl_8030043C;
extern f32 lbl_80300440;
extern f32 lbl_80300444;
extern f32 lbl_80300448;
extern f32 lbl_8030044C;
extern f32 lbl_80300450;
extern "C" void fn_8006B04C(u8* p) {
    *(void**)(p + 0x0) = lbl_80247484;
    *(f32*)(p + 0x4) = -38.0f;
    *(f32*)(p + 0x8) = 397.0f;
    *(f32*)(p + 0xc) = 335.0f;
    *(f32*)(p + 0x10) = 0.55f;
    *(f32*)(p + 0x14) = 0.55f;
    *(f32*)(p + 0x18) = 1.0f;
    *(s16*)(p + 0x1c) = 0;
    *(s16*)(p + 0x1e) = 0;
    *(s16*)(p + 0x20) = 0;
    *(s16*)(p + 0x3c) = 0x32;
    *(s16*)(p + 0x3e) = 0x400;
    *(s16*)(p + 0x40) = 0x10;
    *(s16*)(p + 0x42) = 7;
    *(s16*)(p + 0x44) = 0x78;
    *(s16*)(p + 0x48) = 0x300;
    *(u8*)(p + 0x4a) = 0;
    *(u8*)(p + 0x4b) = 0;
    *(u8*)(p + 0x4c) = 0;
    *(u8*)(p + 0x4d) = 0;
    *(s16*)(p + 0x46) = 0;
    *(f32*)(p + 0x30) = 0.001f;
    *(s16*)(p + 0x36) = 0xb;
    *(s16*)(p + 0x38) = 7;
    *(s16*)(p + 0x34) = 7;
    *(s16*)(p + 0x3a) = 8;
    *(f32*)(p + 0x24) = 0.01f;
    *(f32*)(p + 0x28) = *(s16*)(p + 0x42);
    *(f32*)(p + 0x2c) = 1.0f;
    *(u8*)(p + 0x4e) = 0;
    *(u8*)(p + 0x4f) = 0;
}

extern "C" int fn_8006B240(u8*);
extern "C" void fn_8006B13C(u8* p) {
    fn_8006B240(p);
}

extern char lbl_80280218[];
extern char lbl_802FC970, lbl_802FC974;
extern "C" int fn_8000E124(void*, void*, void*, int, int, int, int, f32);
#pragma push
#pragma dont_inline on
extern "C" int fn_8006B240(u8* p) {
    char* str = lbl_80280218;
    u8* cursor = p;
    for (int i = 0; i < 9; i++, cursor += 4) {
        void* model;
        void* res = fn_800638A4(str + 0x30, ((void**)(str + 0x3c))[i], (char*)lbl_802B7CA0 + 0x2200, 64);
        if (!res) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0xf0, 397, &lbl_802FC970, str + 0x108);
            OSPanic(str + 0xf0, 397, &lbl_802FC974);
        }
        model = ::operator new(0x40);
        if (model) {
            void* anim = fn_800638A4(str + 0x30, ((void**)(str + 0x6c))[i], (char*)lbl_802B7CA0 + 0x2200, 64);
            model = fn_80010334(model, res, 1.0f, 0, 0, (u32)anim, 2, 0, -1, 1, 0, 0, ((u32*)(str + 0xd0))[i]);
        }
        *(void**)(cursor + 0x270) = model;
        if (!*(void**)(cursor + 0x270)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0xf0, 410, &lbl_802FC970, str + 0x118);
            OSPanic(str + 0xf0, 410, &lbl_802FC974);
        }
        if (!*(void**)(*(u8**)(cursor + 0x270) + 4)) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0xf0, 411, &lbl_802FC970, str + 0x128);
            OSPanic(str + 0xf0, 411, &lbl_802FC974);
        }
    }
    dNpc_setAnm(*(void**)(p + 0x284), str + 0x30, 6, 2, 0.0f, 1.0f, 0.0f, -1.0f);
    u8* data = *(u8**)(*(u8**)(*(u8**)(p + 0x284) + 4) + 4);
    void* anim0 = fn_800638A4(str + 0x30, (void*)47, (char*)lbl_802B7CA0 + 0x2200, 64);
    if (!anim0) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0xf0, 424, &lbl_802FC970, str + 0x144);
        OSPanic(str + 0xf0, 424, &lbl_802FC974);
    }
    if (!fn_8000E124(p + 0x294, data + 0x58, anim0, 1, 2, 0, -1, 1.0f)) return 0;
    data = *(u8**)(*(u8**)(*(u8**)(p + 0x274) + 4) + 4);
    void* anim1 = fn_800638A4(str + 0x30, (void*)48, (char*)lbl_802B7CA0 + 0x2200, 64);
    if (!anim1) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0xf0, 431, &lbl_802FC970, str + 0x144);
        OSPanic(str + 0xf0, 431, &lbl_802FC974);
    }
    if (!fn_8000E124(p + 0x2a0, data + 0x58, anim1, 1, 2, 0, -1, 1.0f)) return 0;
    *(void**)(p + 0x2ac) = fn_800638A4(str + 0x30, (void*)51, (char*)lbl_802B7CA0 + 0x2200, 64);
    if (!*(void**)(p + 0x2ac)) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), str + 0xf0, 437, &lbl_802FC970, str + 0x150);
        OSPanic(str + 0xf0, 437, &lbl_802FC974);
    }
    if (!fn_8000DABC(p + 0x2b0, *(u8**)(*(u8**)(*(u8**)(p + 0x288) + 4) + 4) + 0x58, *(void**)(p + 0x2ac), 1, 2, 0, -1, 1.0f)) return 0;
    return 1;
}
#pragma pop
struct MatBlockCB3C {
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void set(int, u32*);
};
struct MatColorCB3C {
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void set(int);
};
struct MaterialCB3C {
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void update();
    u8 pad[0x20];
    MatColorCB3C* block24;
    u32 unk28;
    MatBlockCB3C* block2c;
};
extern "C" void fn_8006CB3C(u8* p, s32 idx, u8 mode);
extern "C" void fn_8006C664(u8* p);
extern "C" void fn_8006CC5C(u8* p);
extern u8 lbl_802FC968;
extern "C" s32 fn_8006B5C0(u8* p) {
    struct AlphaTable {
        u8 v[9];
        inline void copy(const AlphaTable& o) {
            for (int i = 0; i < 9; i++) {
                v[i] = o.v[i];
            }
        }
    };
    *(s32*)(p + 0x2f8) = 0;
    *(s16*)(p + 0x30c) = 0;
    *(s32*)(p + 0x2fc) = 0;
    *(s16*)(p + 0x30e) = 0;
    *(s16*)(p + 0x310) = 0;
    *(s32*)(p + 0x304) = 0;
    *(s32*)(p + 0x300) = -1;
    p[0x318] = 0;
    p[0x31a] = 0;
    p[0x319] = 0;
    p[0x31b] = 0;
    for (s32 i = 0; i < 4; i++) {
        fn_8006CB3C(p, i, 4);
    }
    ((AlphaTable*)((u8*)lbl_802BF814 + 0x20c))->copy(*(AlphaTable*)&lbl_802FC968);
    fn_8006C5B0((s32)p, 0);
    *(f32*)(p + 0x144) = *(f32*)((u8*)lbl_802BF814 + 0x1cc);
    *(f32*)(p + 0x148) = *(f32*)((u8*)lbl_802BF814 + 0x1d0);
    *(f32*)(p + 0x14c) = *(f32*)((u8*)lbl_802BF814 + 0x1d4);
    fn_8006C664(p);
    fn_8006CC5C(p);
    return 4;
}

extern "C" void fn_8002EEEC(int, u16);
extern "C" void fn_8002EF20(int, u32, int, int);
extern "C" int fn_8006CD98(void*, u8);
extern "C" u32 fn_8006CD48(void*);
extern "C" void fn_8006C950(u8*);
extern "C" void fn_8006C5FC(s32);
extern "C" int fn_8006B6D8(u8* p) {
    for (u8 i = 0; i < 4; i++) {
        if (*(u32*)((u8*)lbl_802B7CA0 + 0x3444) & (1 << i)) {
            switch (((u16*)lbl_802BB0FC)[0x72 + i]) {
            case 0x245:
                if (fn_8006CD98(p, i))
                    *(u16*)(p + 0x30C) |= 1 << (i * 2);
                else
                    *(u16*)(p + 0x30C) |= 1 << (i * 2 + 1);
                break;
            case 0x246:
                if (fn_8006CD98(p, i)) {
                    p[0x31A] |= 1 << i;
                    fn_8006CB3C(p, fn_8006CD48(p), i);
                    fn_8006C950(p);
                    s16& value = *(s16*)((u8*)lbl_802BF814 + 0x1F8);
                    value += 5;
                    if (value > 255) value = 255;
                    ++*(u32*)(p + 0x2F8);
                    fn_8002F358(0xF8, 0);
                }
                break;
            }
        }
    }
    fn_8006C5FC((s32)p);
    fn_8006C664(p);
    if (!(*(u32*)((u8*)lbl_802BB0FC + 0x4C) & 2)) {
        if (*(u16*)(p + 0x30C)) {
            fn_8002EEEC(15, *(u16*)(p + 0x30C));
            *(u16*)(p + 0x30C) = 0;
        } else if (*(u32*)(p + 0x304)) {
            fn_8002EF20(8, *(u32*)(p + 0x304), 4, 0);
            *(u32*)(p + 0x304) = 0;
        }
    }
    return 1;
}

extern "C" void fn_8006B8A0(void) {
}

extern "C" void fn_8006B8A4(void* param_1) {
    s32 val = *(s32*)((u8*)lbl_802BB0FC + 0x44);
    if (val < 0xc) return;
    if (0xe <= val) return;
    
    u32 flags = *(u32*)((u8*)lbl_802B7CA0 + 0x3f4);
    if ((flags & 0x08) == 0) return;
    
    *(u8*)((u8*)param_1 + 0x31b) = 1;
    
    u32 flags2 = *(u32*)((u8*)lbl_802B7CA0 + 0x3f4);
    if ((flags2 & 0x80) != 0) {
        void* ptr_base = *(void**)((u8*)param_1 + 0x2a4);
        *(f32*)((u8*)ptr_base + 0x10) = lbl_80300468;
    } else {
        void* ptr_base = *(void**)((u8*)param_1 + 0x2a4);
        *(f32*)((u8*)ptr_base + 0x10) = lbl_8030046C;
    }
    fn_8006C5B0(1);
}

extern "C" void fn_8006B928(void* param_1) {
    u32* arr = (u32*)lbl_80280230;
    u32 i = 0;
    
    for (int j = 0; j < 5; j++) {
        u32 arr_val = arr[j];
        u32 saved_val = *(u32*)((u8*)param_1 + 0x2fc);
        if (arr_val <= saved_val) {
            u32 idx_val = arr[i];
            *(u32*)((u8*)param_1 + 0x2fc) = idx_val;
            return;
        }
        i++;
    }
    
    void* result = (void*)fn_80022434(0x3c);
    *(u32*)((u8*)param_1 + 0x2cc) = (u32)result;
}

extern u32 lbl_802FC710;
extern "C" void fn_8006B9A4(void* param_1) {
    fn_8006C404(param_1);
    if (*(s32*)((u8*)param_1 + 0x2fc) < 480000) {
        *(s32*)((u8*)param_1 + 0x2cc) = *(s32*)((u8*)param_1 + 0x2cc) - 1;
        if (*(s32*)((u8*)param_1 + 0x2cc) == 0) {
            lbl_802FC710 = lbl_802FC710 * 0x19660d + 0x3c6ef35f;
            *(u16*)((u8*)param_1 + 0x30e) += (lbl_802FC710 << 1) & 0xC000;
            fn_8006C5B0((s32)param_1, 2);
        }
    } else {
        fn_8006C5B0((s32)param_1, 6);
    }
}

extern "C" void fn_8006BA44(void* param_1) {
    *(u16*)((u8*)param_1 + 0x310) = 0;
    fn_80030534((u8*)param_1 + 0x2ec, 0x58, 1);
}

extern "C" void fn_8006BA78(void* param_1) {
    fn_8006C404(param_1);
    *(u16*)((u8*)param_1 + 0x310) += *(s16*)((u8*)lbl_802BF814 + 0x1fc);
    if (*(u16*)((u8*)param_1 + 0x310) >= *(s16*)((u8*)lbl_802BF814 + 0x1fa)) {
        *(u16*)((u8*)param_1 + 0x310) = *(s16*)((u8*)lbl_802BF814 + 0x1fa);
        fn_8006C5B0((s32)param_1, 3);
    }
}

extern "C" void fn_8006BADC(void) {
}

extern "C" void fn_8006BAE0(void* param_1) {
    fn_8006C404(param_1);

    s32 limit = *(s32*)((u8*)&lbl_802BB0FC + 0x58);
    s32 val = *(s32*)((u8*)param_1 + 0x2fc);
    s32 flag = 0;

    if (val <= limit) {
        flag = 1;
    }
    if (flag != 0) {
        fn_8006C5B0((s32)param_1, 4);

        void* ptr = &lbl_802BF814;
        s16 counter = *(s16*)((u8*)ptr + 0x1f8);
        counter += 10;
        *(s16*)((u8*)ptr + 0x1f8) = counter;

        if ((s32)counter > 0xff) {
            *(s16*)((u8*)ptr + 0x1f8) = 0xff;
        }
    }
}

extern "C" void fn_8006BB68(void* param_1) {
    u32 val1 = *(u16*)((u8*)param_1 + 0x30e);
    *(u16*)((u8*)param_1 + 0x312) = (val1 & 0xf000) + 0x800;

    u16 val2 = *(u16*)((u8*)param_1 + 0x310);

    union { u32 i[2]; f64 d; } conv;
    conv.i[0] = 0x43300000;
    conv.i[1] = val2;

    f32 diff = conv.d - lbl_80300470;
    *(f32*)((u8*)param_1 + 0x2dc) = diff;

    *(s32*)((u8*)param_1 + 0x2cc) = 0;

    fn_80030534((void*)((u8*)param_1 + 0x2ec), 0x59, 1);
    fn_8002F358(0x6a, 0);
}

extern "C" f32 fn_80116314(void* p, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_8006BBDC(u8* p) {
    fn_8006C404(p);
    if (fn_80116314(p + 0x2dc, lbl_80300460, *(f32*)((u8*)lbl_802BF814 + 0x1e0), *(f32*)((u8*)lbl_802BF814 + 0x1e4), *(f32*)((u8*)lbl_802BF814 + 0x1e8)) == lbl_80300460) {
        fn_8006C5B0((s32)p, 5);
    }
    *(s16*)(p + 0x310) = (s16)*(f32*)(p + 0x2dc);
    if ((int)*(u16*)(p + 0x310) < (int)*(s16*)((u8*)lbl_802BF814 + 0x204)) {
        if (*(u16*)(p + 0x312) < *(u16*)(p + 0x30e) && (*(u16*)(p + 0x312) != 0x800 || *(u16*)(p + 0x30e) < 0x1800)) {
            fn_8002F358(0xf6, 0);
            *(u16*)(p + 0x312) = *(u16*)(p + 0x312) + 0x1000;
            *(s32*)(p + 0x2cc) = *(s32*)(p + 0x2cc) + 1;
            *(u32*)(p + 0x2cc) = *(u32*)(p + 0x2cc) & 0xf;
        }
    } else {
        *(u16*)(p + 0x312) = (*(u16*)(p + 0x30e) & 0xf000) + 0x800;
    }
}

extern "C" void fn_8006BCD0(void* param_1) {
    *(s32*)((u8*)param_1 + 0x2cc) = 0;
    *(void**)((u8*)param_1 + 0x2d0) = fn_80022434(0x1e);
}

extern "C" void fn_8006C38C(void) {}

extern "C" void fn_8006C390(s32 param_1) {
    f32 v[3];
    v[0] = lbl_80300460;
    v[1] = lbl_80300460;
    v[2] = lbl_80300460;
    fn_801163D4((u8*)param_1 + 0x144, v);
    if (lbl_80300478 == lbl_80300460) {
        *(u8*)((u8*)param_1 + 0x31b) = 0;
        fn_80017FCC((void*)param_1);
    }
}

extern cXyz lbl_801F9AA8[];
extern cXyz lbl_802C2E08[];
extern s32 lbl_802FF1EC;
extern "C" void fn_8006C404(void* ptr) {
    u8* p = (u8*)ptr;
    if (*(s32*)((u8*)lbl_802BB0FC + 0x44) >= 13) {
        fn_8006C5B0((s32)p, 6);
        return;
    }
    *(cXyz*)(p + 0x128) = fn_8011586C((u8*)lbl_802BF814 + 0x1C0, &lbl_801F9AA8[lbl_802FF1EC]);
    *(cXyz*)(p + 0x144) = lbl_802C2E08[lbl_802FF1EC];
    *(s16*)(p + 0x134) = *(s16*)((u8*)lbl_802BF814 + 0x1d8);
    *(s16*)(p + 0x136) = *(s16*)((u8*)lbl_802BF814 + 0x1da);
    *(s16*)(p + 0x138) = *(s16*)((u8*)lbl_802BF814 + 0x1dc);
    if (p[0x318]) {
        u8* q = p;
        int mask;
        for (int i = 0; i <= 5; i++, q += 4) {
            mask = 1 << i;
            if ((p[0x318] & mask) && fn_80010C6C(*(void**)(q + 0x270), 0, 0, 0)) {
                p[0x318] &= ~mask;
            }
        }
        if (!p[0x318]) {
            dNpc_setAnm(*(void**)(p + 0x284), lbl_80280248, 6, 2, lbl_80300460, lbl_80300448, lbl_80300460, lbl_80300464);
        }
    } else if (!*(u32*)(p + 0x308)) {
        fn_80010C6C(*(void**)(p + 0x284), 0, 0, 0);
    }
    fn_8000D6F4(p + 0x294);
    *(u16*)(p + 0x30E) += *(u16*)(p + 0x310);
}

extern "C" void fn_8006C5B0(s32 param_1, s32 param_2) {
    u32* e = (u32*)(lbl_802804C0 + param_2 * 12);
    u32 a;
    u32 b;
    *(s32*)((u8*)param_1 + 0x2c8) = param_2;
    a = e[0];
    b = e[1];
    *(u32*)((u8*)param_1 + 0x2bc) = a;
    *(u32*)((u8*)param_1 + 0x2c0) = b;
    *(u32*)((u8*)param_1 + 0x2c4) = e[2];
    *(u32*)((u8*)param_1 + 0x2cc) = 0;
    *(u32*)((u8*)param_1 + 0x2d0) = 0;
    *(u32*)((u8*)param_1 + 0x2d4) = 0;
    *(u32*)((u8*)param_1 + 0x2d8) = 0;
    *(u32*)((u8*)param_1 + 0x2e8) = 1;
}

extern "C" void fn_8006C5FC(s32 param_1) {
    if (*(s32*)((u8*)param_1 + 0x2e8) != 0) {
        fn_801E10DC((void*)param_1, lbl_80280418 + *(s32*)((u8*)param_1 + 0x2c8) * 12);
        *(u32*)((u8*)param_1 + 0x2e8) = 0;
    }
    fn_801E10DC((void*)param_1, (u8*)param_1 + 0x2bc);
}

extern f32 lbl_802FF1E8;
extern "C" void fn_801C6910(void*, void*, f32);
extern "C" void fn_8000CBFC(void* m, s16 angle);
extern "C" void fn_8000D350(f32 x, f32 y, f32 z);
#pragma fp_contract off
extern "C" void fn_8006C664(u8* p) {
    Vec scale;
    scale.x = *(f32*)(p + 0x144);
    scale.y = *(f32*)(p + 0x148);
    scale.z = *(f32*)(p + 0x14c);
    fn_801C6910(&scale, &scale, lbl_802FF1E8);

    f32 y = *(f32*)(p + 0x12c) - 15.0f;
    y += 15.0f * scale.y;
    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), y, *(f32*)(p + 0x130));
    fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x134), *(s16*)(p + 0x136), *(s16*)(p + 0x138));
    fn_8000D350(scale.x, scale.y, scale.z);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x270) + 4) + 0x24);

    for (int i = 3; i <= 5; i++) {
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x270 + i * 4) + 4) + 0x24);
    }

    fn_8000CBFC(g_mDoMtx_stack_now, -(u16)*(u16*)(p + 0x30e));
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x278) + 4) + 0x24);

    fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), y, *(f32*)(p + 0x130));
    fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x134), *(s16*)(p + 0x136), *(s16*)(p + 0x138));
    fn_8000D350(scale.x, scale.y, scale.z);
    fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x274) + 4) + 0x24);

    switch (p[0x319]) {
    case 1:
        y = *(f32*)(p + 0x12c) - 15.0f;
        y += 15.0f * scale.y;
        fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), y, *(f32*)(p + 0x130));
        fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x134), *(s16*)(p + 0x136), *(s16*)(p + 0x138));
        fn_8000D350(*(f32*)((u8*)lbl_802BF814 + 0x1cc), *(f32*)((u8*)lbl_802BF814 + 0x1d0), *(f32*)((u8*)lbl_802BF814 + 0x1d4));
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x288) + 4) + 0x24);

        fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), y, *(f32*)(p + 0x130));
        fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x134), *(s16*)(p + 0x136), *(s16*)(p + 0x138));
        fn_8000D350(scale.x, scale.y, scale.z);
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x28c) + 4) + 0x24);
        break;
    case 2:
        fn_801C61AC(g_mDoMtx_stack_now, *(f32*)(p + 0x128), y, *(f32*)(p + 0x130));
        fn_8000C8A4(g_mDoMtx_stack_now, *(s16*)(p + 0x134), *(s16*)(p + 0x136), *(s16*)(p + 0x138));
        fn_8000D350(scale.x, scale.y, scale.z);
        fn_801C5D74(g_mDoMtx_stack_now, *(u8**)(*(u8**)(p + 0x290) + 4) + 0x24);
        break;
    }
}
extern s32 lbl_80280284[];
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8006C950(u8* param_1) {
    s32* tbl;
    u8* base;
    u8* p;
    s32 i;
    param_1[0x318] = 0;
    tbl = lbl_80280284;
    base = lbl_80280248;
    p = param_1;
    for (i = 0; i <= 5; i++) {
        if (*tbl >= 0) {
            dNpc_setAnm(*(void**)(p + 0x270), base, *tbl, 0, lbl_80300460, lbl_8030046C, lbl_80300460, lbl_80300464);
            param_1[0x318] |= 1 << i;
        }
        p += 4;
        tbl++;
    }
}
#pragma pop

#pragma use_lmw_stmw off
extern "C" void fn_8006C9F4(u8* p) {
    s32 i;
    s32 val;
    *(u32*)(p + 0x308) = 0;
    for (i = 0; i <= 7; i++) {
        val = lbl_802802A8[i];
        if (val >= 0) {
            dNpc_setAnm(*(void**)(p + 0x270 + i * 4), lbl_80280248, val, 0, lbl_80300460, lbl_80300448, lbl_80300460, lbl_80300464);
            *(u32*)(p + 0x308) = *(u32*)(p + 0x308) | (1 << i);
        }
    }
}

extern s32 lbl_802802C8[];
extern "C" void fn_8006CA98(u8* p) {
    s32 i;
    s32 val;
    *(u32*)(p + 0x308) = 0;
    for (i = 0; i <= 7; i++) {
        val = lbl_802802C8[i];
        if (val >= 0) {
            dNpc_setAnm(*(void**)(p + 0x270 + i * 4), lbl_80280248, val, 0, lbl_80300460, lbl_80300448, lbl_80300460, lbl_80300464);
            *(u32*)(p + 0x308) = *(u32*)(p + 0x308) | (1 << i);
        }
    }
}

extern u32 lbl_80280514[];
extern s8 lbl_802FF180;
extern u32 lbl_80300480;
extern u32 lbl_80300484;
extern u32 lbl_80300488;
extern u32 lbl_8030048C;
extern u32 lbl_80300490;
extern "C" void fn_8006CB3C(u8* p, s32 idx, u8 mode) {
    static u32 colors[5][1] = {
        lbl_80300480, lbl_80300484, lbl_80300488, lbl_8030048C, lbl_80300490
    };
    MaterialCB3C* mat;
    s32 slot = idx & 3;
    u8* data = *(u8**)(*(u8**)(*(u8**)(p + 0x278) + 4) + 4);
    mat = (*(MaterialCB3C***)(data + 0x60))[slot];
    mat->block24->set(0);
    mat->update();
    mat->block2c->set(2, (u32*)colors[mode]);
    if (mode < 4)
        p[0x314 + slot] = mode;
    else
        p[0x314 + slot] = 0xff;
}

extern "C" void fn_8006CC58(void) {}

struct UnkVObj6CC5C {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(s32); virtual void v26(); virtual u8* v27(s32);
};
typedef void (*VFn_vi)(void*, s32);
typedef void (*VFn_v)(void*);
typedef u8* (*VFn_pi)(void*, s32);
extern "C" void fn_8006CC5C(u8* p) {
    u16 num;
    u8* model;
    UnkVObj6CC5C* obj;
    s32 i;
    u16 j;
    for (i = 0; i <= 5; i++) {
        model = *(u8**)(*(u8**)(*(u8**)(p + 0x270 + i * 4) + 4) + 4);
        num = *(u16*)(model + 0x5c);
        for (j = 0; j < num; j++) {
            obj = (*(UnkVObj6CC5C***)(model + 0x60))[j];
            (*(UnkVObj6CC5C**)((u8*)obj + 0x24))->v25(0);
            obj->v9();
            u8* r = (*(UnkVObj6CC5C**)((u8*)obj + 0x2c))->v27(2);
            r[3] = ((u8*)lbl_802BF814)[0x20c + i];
        }
    }
}

extern "C" u32 fn_8006CD30(void* param_1) {
    return ((s32)(*(u16*)((u8*)param_1 + 0x30e) + 0x2000) / 0x4000) & 3;
}

extern "C" u32 fn_8006CD48(void* param_1) {
    u8* p = (u8*)param_1;
    u32 r;
    if (*(s32*)(p + 0x300) < 0) {
        u32 v = ((s32)(*(u16*)(p + 0x30e) + 0x2000) / 0x4000) & 3;
        *(u32*)(p + 0x300) = v;
        r = v;
    } else {
        r = *(s32*)(p + 0x300);
    }
    *(s32*)(p + 0x300) += 1;
    *(u32*)(p + 0x300) &= 3;
    return r;
}

extern "C" int fn_8006CD98(void* param_1, u8 param_2) {
    u8* p = (u8*)param_1;
    if (*(s32*)(p + 0x2c8) > 4) {
        return 0;
    }
    return (u32)__cntlzw(p[0x31a] & (1 << param_2)) >> 5;
}

extern "C" int fn_8006B15C(void);
extern "C" void fn_8006CDCC(void) {
    fn_8006B15C();
}

extern "C" int fn_8006CDEC(void) {
    fn_800636F4((s32)&lbl_80280248, (u8*)lbl_802B7CA0 + 0x2200, 0x40);
    return 1;
}

extern "C" int fn_8006B6D8(u8*);
extern "C" void fn_8006CE28(u8* p) {
    fn_8006B6D8(p);
}

extern "C" void J3DMaterialTable_removeTevRegAnimator(void*, void*);
extern "C" int fn_8006CE48(u8* p) {
    if (p[0x31b]) {
        u8* data;
        int i;
        u8* shared;
        u8* slot;
        u8* loopLight;
        u8* light;
        switch (p[0x319]) {
        case 1: {
            light = p + 0x180;
            fn_80041268(*(void**)(*(u8**)(p + 0x288) + 4), light, 0);
            data = *(u8**)(*(u8**)(*(u8**)(p + 0x288) + 4) + 4);
            fn_8000DDAC(p + 0x2b0, data + 0x58, (s32)*(f32*)(*(u8**)(p + 0x2b4) + 0x10));
            mDoExt_McaMorf_updateDL(*(void**)(p + 0x288));
            fn_801AFE98(data + 0x58, *(void**)(p + 0x2b8));
            fn_80041268(*(void**)(*(u8**)(p + 0x28c) + 4), light, 0);
            mDoExt_McaMorf_updateDL(*(void**)(p + 0x28c));
            break;
        }
        case 2:
            fn_80041268(*(void**)(*(u8**)(p + 0x290) + 4), p + 0x180, 0);
            mDoExt_McaMorf_updateDL(*(void**)(p + 0x290));
            break;
        }
        data = *(u8**)(*(u8**)(*(u8**)(p + 0x284) + 4) + 4);
        mDoExt_brkAnm_entry(p + 0x294, data + 0x58, *(f32*)(*(u8**)(p + 0x298) + 0x10));
        mDoExt_McaMorf_updateDL(*(void**)(p + 0x284));
        J3DMaterialTable_removeTevRegAnimator(data + 0x58, *(void**)(p + 0x29c));
        shared = *(u8**)(*(u8**)(*(u8**)(p + 0x274) + 4) + 4);
        mDoExt_brkAnm_entry(p + 0x2a0, shared + 0x58, *(f32*)(*(u8**)(p + 0x2a4) + 0x10));
        slot = p + 4;
        loopLight = p + 0x180;
        for (i = 1; i < 5; ++i, slot += 4) {
            fn_80041268(*(void**)(*(u8**)(slot + 0x270) + 4), loopLight, 0);
            mDoExt_McaMorf_updateDL(*(void**)(slot + 0x270));
        }
        J3DMaterialTable_removeTevRegAnimator(shared + 0x58, *(void**)(p + 0x2a8));
    }
    return 1;
}

extern "C" BOOL fn_8006CFD0(void);
extern "C" BOOL fn_8006CFD0(void)
{
    return TRUE;
}

