#include "types.h"

struct StateObj_800795D4;
typedef BOOL (StateObj_800795D4::*StateFunc_800795D4)(void*);
struct StateObj_800795D4 {
    u8 pad[0x2f6];
    s8 m_2f6;
    u8 pad2[9];
    s16 m_300[4];
    f32 m_308[2];
    u8 pad3[0x148];
    StateFunc_800795D4 m_func;
};
extern StateFunc_800795D4 lbl_80281B98;
extern StateFunc_800795D4 lbl_80281BA4;
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80077da0-0x8007bc94 (37 functions). split_file divides it into the game's real files.

extern void* lbl_80282198[];
extern "C" void fn_8007A404(void* param_1, void* param_2);
extern "C" void fn_800636F4(void* param_1, void* param_2, s32 param_3);
extern "C" void mDoHIO_deleteChild(void* param_1);
extern void* lbl_80281950[];
extern void* lbl_8028216C[];
extern void* lbl_80281904[];
extern s32 lbl_802FCB30;
extern char lbl_802B7CA0[];
extern char lbl_802BB0FC[];
extern char lbl_802C4F3C[];
extern char g_mDoHIO_root[];
extern "C" u8 mDoHIO_createChild(void*, void*, void*);
extern "C" void fn_800797C0(void* param_1);
extern s8 lbl_802FF198;
extern char lbl_80281B70[];
extern f32 lbl_80300640;
extern char g_j3dSys[];
extern f32 lbl_803006D4;
extern "C" void fn_8015AB1C(void* ptr);
extern u16 lbl_801F9E40[];
extern char lbl_80281938[];
extern char lbl_802FCB34[4];
extern char lbl_802FCB38[4];
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void* fn_800638A4(void*, u16, void*, int);
extern "C" BOOL fn_8000DABC(void*, void*, void*, int, int, f32, s16, s16);

// Debug settings (HIO) of this file's NPC; lbl_802C4F3C is the only instance.
struct NpcHIO_80077DA0 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s8 childNo; // mDoHIO_createChild's result, -1: none
    /* 0x08 */ s32 refCount;
    /* 0x0C */ void* npcVtable; // the common NPC settings start here
    /* 0x10 */ s16 unk_0x10[6];
    /* 0x1C */ s16 unk_0x1C[6]; // upper limits
    /* 0x28 */ s16 unk_0x28[6]; // lower limits
    /* 0x34 */ s16 unk_0x34;
    /* 0x36 */ u8 unk_0x36;
    /* 0x38 */ void* subVtable;
    /* 0x3C */ s8 unk_0x3C;
    /* 0x40 */ f32 unk_0x40;
    /* 0x44 */ f32 unk_0x44;
    /* 0x48 */ f32 unk_0x48;
    /* 0x4C */ u8 unk_0x4C[0xC];
    /* 0x58 */ s16 unk_0x58;
    /* 0x5A */ s16 unk_0x5A;
    /* 0x5C */ s16 unk_0x5C;
    /* 0x60 */ f32 unk_0x60;
    /* 0x64 */ f32 unk_0x64;
    /* 0x68 */ f32 unk_0x68;
    /* 0x6C */ f32 unk_0x6C;
    /* 0x70 */ f32 unk_0x70;
    /* 0x74 */ f32 unk_0x74;
    /* 0x78 */ f32 unk_0x78;
    /* 0x7C */ f32 unk_0x7C;
    /* 0x80 */ f32 unk_0x80;
    /* 0x84 */ f32 unk_0x84;
    /* 0x88 */ f32 unk_0x88;
    /* 0x8C */ f32 unk_0x8C;
    /* 0x90 */ f32 unk_0x90;
    /* 0x94 */ f32 unk_0x94;
    /* 0x98 */ f32 unk_0x98;
    /* 0x9C */ f32 unk_0x9C;
    /* 0xA0 */ s16 unk_0xA0;
    /* 0xA2 */ s16 unk_0xA2;
    /* 0xA4 */ s16 unk_0xA4;
    /* 0xA6 */ s16 unk_0xA6;
    /* 0xA8 */ s16 unk_0xA8;
    /* 0xAA */ s16 unk_0xAA;
    /* 0xAC */ s16 unk_0xAC;
    /* 0xAE */ s16 unk_0xAE;
    /* 0xB0 */ s16 unk_0xB0;
    /* 0xB2 */ u8 unk_0xB2;
    /* 0xB3 */ u8 unk_0xB3;
    /* 0xB4 */ u8 unk_0xB4;
    /* 0xB5 */ u8 unk_0xB5;
    /* 0xB6 */ u8 unk_0xB6;
    /* 0xB7 */ u8 unk_0xB7;
    /* 0xB8 */ u8 unk_0xB8;
    /* 0xB9 */ u8 unk_0xB9;
    /* 0xBA */ u8 unk_0xBA;
    /* 0xBB */ u8 unk_0xBB;
    /* 0xBC */ u8 unk_0xBC;
}; // size 0xC0


extern "C" void* fn_80077DA0(void* param_1) {
    NpcHIO_80077DA0* self = (NpcHIO_80077DA0*)param_1;
    NpcHIO_80077DA0* base = self;
    base->vtable = lbl_8028216C;
    self->npcVtable = lbl_80281904;
    self->subVtable = lbl_80282198;
    self->unk_0x3C = -1;
    self->unk_0x40 = 0.0f;
    self->unk_0x44 = 0.0f;
    self->unk_0x48 = 10000.0f;
    self->childNo = -1;
    self->refCount = 0;
    self->unk_0x1C[0] = 0x7fff;
    self->unk_0x1C[1] = 0x7fff;
    self->unk_0x1C[2] = 0x7fff;
    self->unk_0x1C[3] = 0x7fff;
    self->unk_0x1C[4] = 0x7fff;
    self->unk_0x1C[5] = 0x7fff;
    self->unk_0x28[0] = -0x8000;
    self->unk_0x28[1] = -0x8000;
    self->unk_0x28[2] = -0x8000;
    self->unk_0x28[3] = -0x8000;
    self->unk_0x28[4] = -0x8000;
    self->unk_0x28[5] = -0x8000;
    self->unk_0x34 = 0x800;
    self->unk_0x10[0] = 0;
    self->unk_0x10[1] = 0;
    self->unk_0x10[2] = 0;
    self->unk_0x10[3] = 0;
    self->unk_0x10[4] = 0;
    self->unk_0x10[5] = 0;
    self->unk_0x36 = 0;
    self->unk_0xA0 = 0;
    self->unk_0xA2 = -0xc71;
    self->unk_0xA4 = 0;
    self->unk_0xB2 = 0;
    self->unk_0x70 = 1.0f;
    self->unk_0xA6 = 0;
    self->unk_0xBC = 0;
    self->unk_0x60 = 8.0f;
    self->unk_0x64 = 1.0f;
    self->unk_0xB3 = 0;
    self->unk_0xB4 = 0;
    self->unk_0xB5 = 4;
    self->unk_0xBA = 0;
    self->unk_0xA8 = 10;
    self->unk_0xB6 = 1;
    self->unk_0xB7 = 0;
    self->unk_0xAA = 0;
    self->unk_0xB8 = 0;
    self->unk_0xB9 = 0;
    self->unk_0xBB = 0;
    self->unk_0xAC = 300;
    self->unk_0xAE = 600;
    self->unk_0x68 = 0.0f;
    self->unk_0x6C = 0.0f;
    self->unk_0x74 = 5.0f;
    self->unk_0x78 = 5.0f;
    self->unk_0x7C = 0.75f;
    self->unk_0xB0 = 0x1800;
    self->unk_0x58 = -0x400;
    self->unk_0x5A = 0;
    self->unk_0x5C = -0x400;
    self->unk_0x80 = 0.6f;
    self->unk_0x84 = 0.8f;
    self->unk_0x88 = 0.8f;
    self->unk_0x8C = 1.2f;
    self->unk_0x90 = 1.0f;
    self->unk_0x94 = 1.0f;
    self->unk_0x98 = 0.6f;
    self->unk_0x9C = 1.0f;
    return base;
}

extern "C" void* fn_80077F44(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_80282198;
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}

#include "Navi/d_npc_t.h"
#include "dolphin/mtx.h"
#pragma push
#pragma use_lmw_stmw off
Actor_80077F8C::Actor_80077F8C() {}
#pragma pop

extern "C" BOOL fn_8007820C(void);
extern "C" BOOL fn_8007820C(void)
{
    return TRUE;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80078214(char* param_1, char* param_2) {
    u32 i = 0;
    char* data = g_j3dSys;
    u32 off = 0;
    do {
        if (*(u16*)(param_1 + off + 0x16) != 0) {
            char* obj = *(char**)(param_2 + 0x28);
            char* g = *(char**)(*(char**)(data + 0x38) + 0x14);
            char* part = (char*)((void* (*)(void*, u32))((void**)*(void**)obj)[0x50 / 4])(obj, i);
            *(f32*)(part + 0x1c) = *(f32*)(part + 0x1c) - *(f32*)(g + 0x418);
            *(f32*)(part + 0x20) = *(f32*)(part + 0x20) + lbl_803006D4 * *(f32*)(g + 0x41c);
        }
        i++;
        off += 8;
    } while (i < 8);
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800782C0(char* param_1, char* param_2) {
    u32 off = 0;
    char* data = g_j3dSys;
    u32 i = 0;
    do {
        if (*(u16*)(param_1 + off + 0x16) != 0) {
            char* obj = *(char**)(param_2 + 0x28);
            char* g = *(char**)(*(char**)(data + 0x38) + 0x14);
            char* part = (char*)((void* (*)(void*, u32))((void**)*(void**)obj)[0x50 / 4])(obj, i);
            *(f32*)(part + 0x1c) = *(f32*)(part + 0x1c) + *(f32*)(g + 0x418);
            *(f32*)(part + 0x20) = *(f32*)(part + 0x20) + *(f32*)(g + 0x41c);
        }
        i++;
        off += 8;
    } while (i < 8);
}
#pragma pop

extern "C" void fn_80078414(void);
extern "C" void fn_80078364(void) {
    fn_80078414();
}

extern "C" s32 fn_80078E98(void* param_1) {
    char* p = (char*)param_1;
    char* g = lbl_802BB0FC;
    *(char**)(g + 0x38) = p;
    *(s32*)(g + 0x454) = 1;
    *(s32*)(p + 0x15c) = *(s32*)(*(s32*)(p + 0x358) + 4) + 0x24;
    fn_800797C0(p);
    p[0x2f5] = 0;
    p[0x44c] = 0;
    char* flag = lbl_802C4F3C;
    p[0x448] = 4;
    *(s16*)(p + 0x430) = 10;
    p[0x44a] = 0;
    p[0x44b] = 0;
    *(s16*)(p + 0x432) = 0;
    *(s16*)(p + 0x434) = 0;
    p[0x44d] = 1;
    *(f32*)(p + 0x414) = 0.0f;
    p[0x453] = 0;
    lbl_802FF198 = 0;
    p[0x452] = 0;
    p[0x454] = 0;
    p[0x455] = 0;
    p[0x2fc] = 0;
    p[0x456] = 0;
    if (flag[4] < 0) {
        flag[4] = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_80281B70, flag);
    }
    *(s32*)(lbl_802C4F3C + 8) += 1;
    return 4;
}

extern "C" s16 fn_80015CA4(s16*);
extern "C" s16 fn_80064C40(s16, s16);
extern "C" void fn_8007A244(void* param_1, s32 index);
extern "C" BOOL fn_8007A348(void* param_1);
extern "C" BOOL fn_800793E0(void* actor) {
    struct Actor {
        u8 pad[0x2d8];
        s32 requested;
        u8 pad2[0x1a];
        s8 m_2f6;
        u8 pad3[9];
        s16 m_300[4];
        f32 m_308[2];
        u8 pad4[0xd4];
        s32 index;
        u8 pad5[0x70];
        BOOL (Actor::*m_func)(void*);
    };
    Actor* self = (Actor*)actor;
    s32 id = self->requested;
    if (self->m_2f6 == 0) {
        *(u32*)(lbl_802BB0FC + 0x45c) |= 1;
        self->m_2f6++;
        fn_8007A244(self, id);
        self->m_300[0] = fn_80064C40(*(s16*)(lbl_802C4F3C + 0xac), *(s16*)(lbl_802C4F3C + 0xae));
        self->m_300[1] = self->m_300[0];
    } else if (self->m_2f6 == -1) {
        *(u32*)(lbl_802BB0FC + 0x45c) &= ~1;
    } else if ((*(u32*)(lbl_802BB0FC + 0x45c) & 0x40) || self->index != id) {
        fn_8007A244(self, id);
        *(u32*)(lbl_802BB0FC + 0x45c) &= ~0x40;
        self->m_300[1] = self->m_300[0];
        if (id == 12) {
            self->index = 19;
            self->requested = self->index;
            *(s32*)(lbl_802BB0FC + 0x454) = self->index;
        }
    } else {
        fn_8007A348(self);
        if ((*(u32*)(lbl_802BB0FC + 0x45c) & 8) && !fn_80015CA4(&self->m_300[1])) {
            typedef BOOL (Actor::*Action)(void*);
            extern Action lbl_80281B8C;
            Action f = lbl_80281B8C;
            if (self->m_func != f) {
                if (self->m_func) {
                    self->m_2f6 = -1;
                    (self->*self->m_func)(0);
                }
                self->m_func = f;
                self->m_2f6 = 0;
                self->m_300[0] = 0;
                self->m_300[1] = 0;
                self->m_300[2] = 0;
                self->m_300[3] = 0;
                self->m_308[0] = 0.0f;
                self->m_308[1] = 0.0f;
                (self->*self->m_func)(0);
            }
        }
    }
    return TRUE;
}

extern "C" BOOL fn_8007A348(void*);
extern "C" BOOL fn_800795D4(StateObj_800795D4* self) {
    if (self->m_2f6 == 0) {
        self->m_2f6++;
    } else if (self->m_2f6 == -1) {
        *(u32*)(lbl_802BB0FC + 0x45c) &= ~0x1;
    } else if (!(*(u32*)(lbl_802BB0FC + 0x45c) & 8)) {
        StateFunc_800795D4 f = lbl_80281B98;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_2f6 = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_2f6 = 0;
            self->m_300[0] = 0;
            self->m_300[1] = 0;
            self->m_300[2] = 0;
            self->m_300[3] = 0;
            self->m_308[0] = 0.0f;
            self->m_308[1] = 0.0f;
            (self->*self->m_func)(0);
        }
    } else if (fn_8007A348(self)) {
        StateFunc_800795D4 f = lbl_80281BA4;
        if (self->m_func != f) {
            if (self->m_func) {
                self->m_2f6 = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = f;
            self->m_2f6 = 0;
            self->m_300[0] = 0;
            self->m_300[1] = 0;
            self->m_300[2] = 0;
            self->m_300[3] = 0;
            self->m_308[0] = 0.0f;
            self->m_308[1] = 0.0f;
            (self->*self->m_func)(0);
        }
    }
    return TRUE;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" BOOL fn_80079890(void* param_1, s32 index) {
    struct BtpEntry {
        u16 resIdx;
        u16 loopMode;
        f32 speed;
        s16 startFrame;
        s16 endFrame;
    };
    struct DataPool {
        u8 pad0[0xac];
        char fileName[0x1cc];
        BtpEntry btpData[10];
        char assertMsg[0x40];
    };
    char* p = (char*)param_1;
    char* modelData;
    BtpEntry* entry;
    *(s32*)(p + 0x3f0) = index;
    DataPool* pool = (DataPool*)lbl_80281938;
    entry = pool->btpData;
    entry += *(s32*)(p + 0x3f0);
    *(u16*)(p + 0x42c) = entry->resIdx;
    modelData = (*(char****)(p + 0x358))[1][1];
    *(void**)(p + 0x35c) = fn_800638A4(&lbl_802FCB30, lbl_801F9E40[*(u16*)(p + 0x42c)], lbl_802B7CA0 + 0x2200, 0x40);
    if (*(void**)(p + 0x35c) == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), pool->fileName, 0x5a3, lbl_802FCB34, pool->assertMsg);
        OSPanic(pool->fileName, 0x5a3, lbl_802FCB38);
    }
    if (!fn_8000DABC(p + 0x360, modelData + 0x58, *(void**)(p + 0x35c), 1, entry->loopMode, entry->speed, entry->startFrame, entry->endFrame)) {
        return FALSE;
    }
    *(s16*)(p + 0x420) = 0;
    *(s16*)(p + 0x422) = 0;
    return TRUE;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" BOOL fn_800799B0(void* param_1, s32 index) {
    struct BtpEntry {
        u16 resIdx;
        u16 loopMode;
        f32 speed;
        s16 startFrame;
        s16 endFrame;
    };
    struct DataPool {
        u8 pad0[0xac];
        char fileName[0x1cc];
        BtpEntry btpData[10];
        char assertMsg[0x40];
    };
    char* p = (char*)param_1;
    DataPool* pool = (DataPool*)lbl_80281938;
    if (*(s32*)(p + 0x3f0) != index) {
        BtpEntry* entry;
        char* modelData;
        *(s32*)(p + 0x3f0) = index;
        entry = pool->btpData;
        entry += *(s32*)(p + 0x3f0);
        *(u16*)(p + 0x42c) = entry->resIdx;
        modelData = (*(char****)(p + 0x358))[1][1];
        *(void**)(p + 0x35c) = fn_800638A4(&lbl_802FCB30, lbl_801F9E40[*(u16*)(p + 0x42c)], lbl_802B7CA0 + 0x2200, 0x40);
        if (*(void**)(p + 0x35c) == nullptr) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), pool->fileName, 0x5a3, lbl_802FCB34, pool->assertMsg);
            OSPanic(pool->fileName, 0x5a3, lbl_802FCB38);
        }
        if (!fn_8000DABC(p + 0x360, modelData + 0x58, *(void**)(p + 0x35c), 1, entry->loopMode, entry->speed, entry->startFrame, entry->endFrame)) {
            return FALSE;
        }
        *(s16*)(p + 0x420) = 0;
        *(s16*)(p + 0x422) = 0;
        return TRUE;
    }
    return TRUE;
}
#pragma pop

extern u16 lbl_801F9E54[];
#pragma push
#pragma use_lmw_stmw off
extern "C" BOOL fn_80079AE4(void* param_1, s32 index) {
    struct BtpEntry {
        u16 resIdx;
        u16 loopMode;
        f32 speed;
        s16 startFrame;
        s16 endFrame;
    };
    struct DataPool {
        u8 pad0[0xac];
        char fileName[0x254];
        BtpEntry btpData[9];
        char assertMsg[0x40];
    };
    char* p = (char*)param_1;
    char* modelData;
    BtpEntry* entry;
    *(s32*)(p + 0x3f8) = index;
    DataPool* pool = (DataPool*)lbl_80281938;
    entry = pool->btpData + *(s32*)(p + 0x3f8);
    *(u16*)(p + 0x42e) = entry->resIdx;
    modelData = (*(char***)(p + 0x378))[1];
    *(void**)(p + 0x37c) = fn_800638A4(&lbl_802FCB30, lbl_801F9E54[*(u16*)(p + 0x42e)], lbl_802B7CA0 + 0x2200, 0x40);
    if (*(void**)(p + 0x37c) == nullptr) {
        JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), pool->fileName, 0x5e1, lbl_802FCB34, pool->assertMsg);
        OSPanic(pool->fileName, 0x5e1, lbl_802FCB38);
    }
    if (!fn_8000DABC(p + 0x380, modelData + 0x58, *(void**)(p + 0x37c), 1, entry->loopMode, entry->speed, entry->startFrame, entry->endFrame)) {
        return FALSE;
    }
    *(f32*)(p + 0x408) = 1.0f;
    p[0x446] = 0;
    *(f32*)(p + 0x404) = *(f32*)(*(char**)(p + 0x384) + 0x10);
    return TRUE;
}

#pragma push
#pragma use_lmw_stmw off
extern "C" BOOL fn_80079C10(void* param_1, s32 index) {
    struct BtpEntry {
        u16 resIdx;
        u16 loopMode;
        f32 speed;
        s16 startFrame;
        s16 endFrame;
    };
    struct DataPool {
        u8 pad0[0xac];
        char fileName[0x254];
        BtpEntry btpData[9];
        char assertMsg[0x40];
    };
    char* p = (char*)param_1;
    DataPool* pool = (DataPool*)lbl_80281938;
    if (*(s32*)(p + 0x3f8) != index) {
        BtpEntry* entry;
        char* modelData;
        *(s32*)(p + 0x3f8) = index;
        entry = pool->btpData;
        entry += *(s32*)(p + 0x3f8);
        *(u16*)(p + 0x42e) = entry->resIdx;
        modelData = (*(char***)(p + 0x378))[1];
        *(void**)(p + 0x37c) = fn_800638A4(&lbl_802FCB30, lbl_801F9E54[*(u16*)(p + 0x42e)], lbl_802B7CA0 + 0x2200, 0x40);
        if (*(void**)(p + 0x37c) == nullptr) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), pool->fileName, 0x5e1, lbl_802FCB34, pool->assertMsg);
            OSPanic(pool->fileName, 0x5e1, lbl_802FCB38);
        }
        if (!fn_8000DABC(p + 0x380, modelData + 0x58, *(void**)(p + 0x37c), 1, entry->loopMode, entry->speed, entry->startFrame, entry->endFrame)) {
            return FALSE;
        }
        *(f32*)(p + 0x408) = 1.0f;
        p[0x446] = 0;
        *(f32*)(p + 0x404) = (*(f32**)(p + 0x384))[4];
        return TRUE;
    }
    return TRUE;
}
#pragma pop

#pragma pop

#pragma pop

extern char lbl_80281938[];
extern char lbl_802FCB34[4];
extern char lbl_802FCB38[4];
extern "C" void* JUTAssertion_getSDevice();
extern "C" void JUTAssertion_showAssert_f(void*, const char*, int, const char*, ...);
extern "C" void OSPanic(const char*, int, const char*, ...);
extern "C" void* fn_800638A4(void*, u16, void*, int);
extern "C" BOOL fn_8000DE00(void*, void*, void*, int, u16, f32, s16, s16);
#pragma push
#pragma optimization_level 3
#pragma use_lmw_stmw off
extern "C" BOOL fn_80079D50(void* param_1, s32 index) {
    struct Entry { u16 id; u16 mode; f32 speed; s16 start; s16 end; };
    struct DataPool {
        u8 pad0[0xac];
        char fileName[0x380 - 0xac];
        u16 ids[8];
        Entry entries[9];
        char assertMsg[0x40];
    };
    struct Actor {
        u8 pad[0x448];
        BOOL setAnm(s32 index) {
            *(s32*)((u8*)this + 0x3f4) = index;
            DataPool* pool = (DataPool*)lbl_80281938;
            void* res;
            Entry* entry = pool->entries;
            u16* id = pool->ids;
            char* model;
            entry += *(s32*)((u8*)this + 0x3f4);
            *(u16*)((u8*)this + 0x42a) = entry->id;
            model = (*(char***)((u8*)this + 0x378))[1];
            id += *(u16*)((u8*)this + 0x42a);
            res = fn_800638A4(&lbl_802FCB30, *id, lbl_802B7CA0 + 0x2200, 0x40);
            if (!res) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), pool->fileName, 0x61f, lbl_802FCB34, pool->assertMsg);
                OSPanic(pool->fileName, 0x61f, lbl_802FCB38);
            }
            if (!fn_8000DE00((u8*)this + 0x38c, model + 0x58, res, 1, entry->mode, entry->speed, entry->start, entry->end)) {
                return FALSE;
            }
            *(f32*)((u8*)this + 0x410) = entry->speed;
            ((u8*)this)[0x447] = 0;
            *(f32*)((u8*)this + 0x40c) = (*(f32**)((u8*)this + 0x390))[4];
            return TRUE;
        }
    };
    return ((Actor*)param_1)->setAnm(index);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" BOOL fn_80079E60(char* p, s32 index) {

    char* base = lbl_80281938;
    if (*(s32*)(p + 0x3f4) != index) {
        *(s32*)(p + 0x3f4) = index;
        char* model = (*(char***)(p + 0x378))[1];
        char (*entries)[12] = (char (*)[12])(base + 0x390);
        char* entry = entries[*(s32*)(p + 0x3f4)];
        *(u16*)(p + 0x42a) = *(u16*)entry;
        u16* ids = (u16*)(base + 0x380);
        void* res = fn_800638A4(&lbl_802FCB30, ids[*(u16*)(p + 0x42a)], lbl_802B7CA0 + 0x2200, 0x40);
        if (!res) {
            JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xac, 0x61f, lbl_802FCB34, base + 0x3fc);
            OSPanic(base + 0xac, 0x61f, lbl_802FCB38);
        }
        if (!fn_8000DE00(p + 0x38c, model + 0x58, res, 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
            return FALSE;
        }
        *(f32*)(p + 0x410) = *(f32*)(entry + 4);
        p[0x447] = 0;
        *(f32*)(p + 0x40c) = (*(f32**)(p + 0x390))[4];
        return TRUE;
    }
    return TRUE;
}

extern "C" u32 fn_801E63D0();
extern "C" u8 fn_8000D6F4(void*);
extern "C" BOOL fn_80079F84(void* param_1) {
    char* p = (char*)param_1;
    char* base = (char*)lbl_80281938;
    if (!p[0x444]) {
        if (*(int*)(p + 0x3f8) != 0) {
                *(int*)(p + 0x3f8) = 0;
            char* entry = base + 0x300;
            entry += *(int*)(p + 0x3f8) * 12;
                *(u16*)(p + 0x42e) = *(u16*)entry;
            char* model = *(char**)(*(char**)(p + 0x378) + 4);
                *(void**)(p + 0x37c) = fn_800638A4(&lbl_802FCB30, lbl_801F9E54[*(u16*)(p + 0x42e)], lbl_802B7CA0 + 0x2200, 0x40);
            if (!*(void**)(p + 0x37c)) {
                JUTAssertion_showAssert_f(JUTAssertion_getSDevice(), base + 0xac, 0x5e1, lbl_802FCB34, base + 0x36c);
                OSPanic(base + 0xac, 0x5e1, lbl_802FCB38);
            }
            if (fn_8000DABC(p + 0x380, model + 0x58, *(void**)(p + 0x37c), 1, *(u16*)(entry + 2), *(f32*)(entry + 4), *(s16*)(entry + 8), *(s16*)(entry + 10))) {
                *(f32*)(p + 0x408) = 1.0f;
                p[0x446] = 0;
                *(f32*)(p + 0x404) = *(f32*)(*(char**)(p + 0x384) + 0x10);
            }
        }
        u32 index = fn_801E63D0() & 7;
        volatile s16* delays = (s16*)(base + 0x414);
        *(s16*)(p + 0x426) = delays[index];
        ++p[0x444];
    } else if (p[0x444] != -1) {
        p[0x446] = fn_8000D6F4(p + 0x380);
        f32 speed = (*(f32**)(p + 0x384))[3];
        if (speed < 0.0f) {
            if (*(f32*)(p + 0x404) < (*(f32**)(p + 0x384))[4])
                p[0x446] = 1;
        } else if (*(f32*)(p + 0x404) > (*(f32**)(p + 0x384))[4]) {
            p[0x446] = 1;
        }
        *(f32*)(p + 0x404) = (*(f32**)(p + 0x384))[4];
        if (speed == 0.0f && !fn_80015CA4((s16*)(p + 0x426))) {
            u32 index = fn_801E63D0() & 7;
        volatile s16* delays = (s16*)(base + 0x414);
        *(s16*)(p + 0x426) = delays[index];
            (*(f32**)(p + 0x384))[3] = *(f32*)(p + 0x408);
        }
    }
    return TRUE;
}

#pragma pop

#pragma pop
extern "C" u8 fn_8000D6F4(void* param_1);
extern "C" BOOL fn_8007A190(void* param_1) {
    char* p = (char*)param_1;
    if (p[0x443] == 0) {
        p[0x443] = p[0x443] + 1;
    } else if (p[0x443] != -1) {
        float* sample;
        p[0x447] = fn_8000D6F4(p + 0x38c);
        sample = *(float**)(p + 0x390);
        if (sample[3] < 0.0f) {
            if (*(float*)(p + 0x40c) < sample[4]) {
                p[0x447] = 1;
            }
        } else if (sample[3] > 0.0f) {
            if (*(float*)(p + 0x40c) > sample[4]) {
                p[0x447] = 1;
            }
        }
        *(float*)(p + 0x40c) = (*(float**)(p + 0x390))[4];
    }
    return TRUE;
}

extern s8 lbl_801F9E10[];
extern "C" void fn_8007A244(void* param_1, s32 index) {
    char* p = (char*)param_1;
    *(s32*)(p + 0x3e4) = index;
    *(s32*)(p + 0x3e8) = 0;
    s32* table = (s32*)lbl_80281950[*(s32*)(p + 0x3e4)];
    fn_8007A404(param_1, (void*)table[*(s32*)(p + 0x3e8) * 2]);
    *(s32*)(p + 0x3ec) = table[*(s32*)(p + 0x3e8) * 2 + 1];
    s32 id = *(s32*)(p + 0x3e4);
    if (id != 3 && id != 15 && id != 16 && id != 17 && id != 21 && id != 22 &&
        id != 23 && id != 26 && id != 27 && id != 28) {
        lbl_802FF198 = lbl_801F9E10[id];
        id = *(s32*)(p + 0x3e4);
        if (id == 2 || id == 13 || id == 20 || id == 25) {
            p[0x453] = lbl_802FF198;
        }
    }
}

extern "C" BOOL fn_8007A348(void* param_1) {
    char* p = (char*)param_1;
    if (p[0x445] != 0) {
        s32* table = (s32*)lbl_80281950[*(s32*)(p + 0x3e4)];
        s32 count = *(s32*)(p + 0x3ec);
        if (count == 0) {
            *(s32*)(p + 0x3e8) += 1;
            fn_8007A404(param_1, (void*)table[*(s32*)(p + 0x3e8) * 2]);
            *(s32*)(p + 0x3ec) = table[*(s32*)(p + 0x3e8) * 2 + 1];
        } else if (count > 0) {
            *(s32*)(p + 0x3ec) = count - 1;
            fn_8007A404(param_1, (void*)table[*(s32*)(p + 0x3e8) * 2]);
        } else {
            return 1;
        }
    }
    return 0;
}

extern s16 lbl_802819D8[];
extern "C" s16 fn_80116708(s16*, s16, s16, s16, s16);
extern "C" void fn_8007AE34(u8* p) {
    if (p[0x44c] == 0) {
        *(s16*)(p + 0x436) = lbl_802819D8[p[0x448]];
        *(s16*)(p + 0x438) = *(s16*)(p + 0x436) - *(s16*)(p + 0x434);
        p[0x44c]++;
        p[0x449] = p[0x448];
    } else if (p[0x44c] != -1) {
        if (p[0x449] != p[0x448]) {
            p[0x44c] = 0;
        }
        if (p[0x44c] == 1) {
            s16 rest;
            if (p[0x44b] != 0) {
                rest = fn_80116708((s16*)(p + 0x434), *(s16*)(p + 0x436), *(s16*)(p + 0x430), 0x1000, 0x100);
                *(s16*)(p + 0x342) = *(s16*)(p + 0x434);
            } else {
                rest = fn_80116708((s16*)(p + 0x432), *(s16*)(p + 0x438), *(s16*)(p + 0x430), 0x1000, 0x100);
                *(s16*)(p + 0x33c) = *(s16*)(p + 0x432);
            }
            if (rest == 0) {
                p[0x44c]++;
            }
        } else if (p[0x44c] == 2) {
            if (p[0x44a] == 0 && p[0x44b] == 0) {
                s16 rest = fn_80116708((s16*)(p + 0x434), *(s16*)(p + 0x436), *(s16*)(p + 0x430), 0x1000, 0x100);
                *(s16*)(p + 0x342) = *(s16*)(p + 0x434);
                *(s16*)(p + 0x432) = *(s16*)(p + 0x436) - *(s16*)(p + 0x434);
                *(s16*)(p + 0x33c) = *(s16*)(p + 0x432);
                if (rest == 0) {
                    p[0x44c]++;
                }
            }
        }
        p[0x449] = p[0x448];
        *(f32*)(p + 0x414) = *(s16*)(p + 0x432) / 4096.0f;
    }
}

extern "C" void fn_8000CEC4(void*, int);
extern "C" void __register_global_object(void*, void (*)(void*, int), void*);
extern "C" void fn_801C5D74(Mtx, Mtx);
extern "C" void fn_8007AFDC(void*, Vec*, Vec*, f32*, f32*);
extern "C" f32 fn_80116314(f32*, f32, f32, f32, f32);
extern s8 lbl_802FF199;
extern Vec lbl_802C5008, lbl_80281FB8[];
extern u8 lbl_802C4FFC[], g_NaviCameraStatus;
extern f32 lbl_802F0BC0[][2];
static inline f32 npcSin(u16 a) { return lbl_802F0BC0[a >> 5][0]; }
static inline f32 npcCos(u16 a) { return lbl_802F0BC0[a >> 5][1]; }
extern f32 lbl_80300644, lbl_8030072C, lbl_80300730, lbl_80300734, lbl_80300738, lbl_8030073C, lbl_80300740, lbl_80300744;
static inline void setTargetPos(Vec* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

extern "C" void fn_8007B3B8(u8* p) {
    Mtx m;
    Vec dir, target;
    f32 x, y;
    if (!lbl_802FF199) {
        lbl_802C5008.x = 0.0f;
        lbl_802C5008.z = 0.0f;
        lbl_802C5008.y = 1.0f;
        __register_global_object(&lbl_802C5008, fn_8000CEC4, lbl_802C4FFC);
        lbl_802FF199 = 1;
    }
    fn_801C5D74((*(Mtx**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc))[(s8)p[0x451]], m);
    PSMTXMultVecSR(m, &lbl_802C5008, &dir);
    if (*(int*)(p + 0x3e0) == 14) {
        if (*(f32*)(p + 0x400) > lbl_8030072C && *(f32*)(p + 0x400) < lbl_80300730)
            p[0x456] = 1;
        else
            p[0x456] = 0;
    } else {
        p[0x456] = 0;
    }
    if (p[0x456] == 1) {
        f32 (*joint)[4] = (*(Mtx**)(*(u8**)(*(u8**)(*(u8**)(p + 0x358) + 4) + 0x84) + 0xc))[(s8)p[0x441]];
        setTargetPos(&target, joint[0][3], joint[1][3], joint[2][3]);
    } else if (p[0x448] == 4) {
        u8* camera = *(u8**)(lbl_802B7CA0 + 0x13e4);
        if (*(int*)(lbl_802BB0FC + 0x424) == 2 && !g_NaviCameraStatus) {
            target.x = *(f32*)(camera + 0xd8);
            target.y = *(f32*)(camera + 0xdc);
            target.z = *(f32*)(camera + 0xe0);
        } else {
            u16 angle = *(s16*)(p + 0x13e);
            f32 scale = lbl_80300644;
            f32 h = *(f32*)(p + 0x12c) - lbl_80300734;
            f32 c = npcCos(angle);
            f32 a = npcSin(angle);
            target.y = h;
            target.z = scale * c;
            target.x = scale * a;
        }
    } else {
        setTargetPos(&target, lbl_80281FB8[p[0x448]].x, *(f32*)(p + 0x12c), lbl_80281FB8[p[0x448]].z);
    }
    if (*(u32*)(lbl_802BB0FC + 0x45c) & 0x80) {
        if (!*(int*)(p + 0x3f4))
            fn_8007AFDC(p, &dir, &target, &x, &y);
        else {
            x = 0.0f;
            y = 0.0f;
        }
    } else {
        x = 0.0f;
        y = lbl_80300738;
    }
    fn_80116314((f32*)(p + 0x418), x, lbl_8030073C, lbl_80300740, lbl_80300744);
    fn_80116314((f32*)(p + 0x41c), y, lbl_8030073C, lbl_80300740, lbl_80300744);
}

extern "C" void fn_80078384(void);
extern "C" void fn_8007BB2C(void) {
    fn_80078384();
}

extern "C" void fn_8007A404(void* param_1, void* param_2);
extern "C" void fn_800636F4(void* param_1, void* param_2, s32 param_3);
extern "C" void mDoHIO_deleteChild(void* param_1);
extern "C" BOOL fn_8007BB4C(void) {
    *(s32*)((char*)lbl_802BB0FC + 0x38) = 0;
    fn_800636F4((void*)&lbl_802FCB30, lbl_802B7CA0 + 0x2200, 0x40);
    s8* st = (s8*)lbl_802C4F3C;
    s8 flag = st[4];
    if (flag >= 0) {
        if (--*(s32*)(st + 8) == 0) {
            mDoHIO_deleteChild(g_mDoHIO_root + 4);
            st[4] = -1;
        }
    }
    return 1;
}

extern "C" void fn_8007B638(void);
extern "C" void fn_8007BBD8(void) {
    fn_8007B638();
}

extern "C" void fn_80078F94(void);
extern "C" void fn_8007BBF8(void) {
    fn_80078F94();
}

extern "C" BOOL fn_8007BC18(void);
extern "C" BOOL fn_8007BC18(void)
{
    return TRUE;
}

extern "C" void* fn_8007BC20(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = lbl_8028216C;
        if ((s32)param_1 + 0x38 != 0) {
            *(void**)((char*)param_1 + 0x38) = lbl_80282198;
        }
        if ((s32)param_1 + 0xc != 0) {
            *(void**)((char*)param_1 + 0xc) = lbl_80281904;
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

