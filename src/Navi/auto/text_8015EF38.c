#include "dolphin/os/OSFastCast.h"
#include "dolphin/os/OSCache.h"
typedef void (*VirtualMethod0)(void*, s16);
typedef void (*DispatchFn)(void*, void*, int, void*, void*);

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015ef38-0x8015f638 (11 functions). split_file divides it into the game's real files.

extern "C" void fn_8015F400(void);
extern "C" void fn_80166B58(void*, void*);
extern "C" void fn_801BDDBC(void*, void*, int);
extern "C" void JKRHeap_free(void*, int);
extern "C" void fn_80166B70(void*, int);
extern "C" void fn_801BDE1C(void*, void*, int);
extern "C" void fn_80166650(void*);
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_80166C08(void*, int);
extern "C" void fn_80166FC4(void*, void*);
extern "C" void* fn_8015A9A8(u32, void*, int);
extern "C" void fn_80166DF4(void*, void*, void*);
extern "C" void* fn_8015EF38(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern u8 lbl_80297AB0[];
#pragma push
#pragma use_lmw_stmw off
extern "C" void* JKRAramBlock_construct(u8* p, u32 a, u32 b, u32 c, u8 d, u8 e) {
    *(void**)p = lbl_80297AB0;
    fn_80166B58(p + 4, p);
    *(u32*)(p + 0x14) = a;
    *(u32*)(p + 0x18) = b;
    *(u32*)(p + 0x1c) = c;
    *(u8*)(p + 0x20) = d;
    *(u8*)(p + 0x21) = e;
    return p;
}

extern "C" void* fn_8015F000(void* self, s16 param_2) {
    if (self != 0) {
        *(void**)self = lbl_80297AB0;
        u8* p = (u8*)self;
        void* r3 = *(void**)(p + 0x8);
        u8* q = *(u8**)(p + 0xc);
        if (q != 0) {
            u8* o = *(u8**)q;
            *(s32*)(o + 0x1c) += *(s32*)(p + 0x18) + *(s32*)(p + 0x1c);
            fn_80166FC4(r3, p + 4);
        } else {
            *(s32*)(p + 0x1c) = *(s32*)(p + 0x1c) + *(s32*)(p + 0x18);
            *(s32*)(p + 0x18) = 0;
        }
        if (p + 4 != 0) {
            fn_80166B70(p + 4, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(self);
        }
    }
    return self;
}

extern "C" void fn_80166B58(void*, void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" u8* fn_8015F0BC(u8* p, s32 a, u8 b, u8* d) {
    u8* o;
    s32 off;
    s32 rem;
    s32 size = *(s32*)(p + 0x1c);
    off = *(s32*)(p + 0x14) + *(s32*)(p + 0x18);
    rem = size - a;
    o = (u8*)fn_8015A9A8(0x24, *(void**)(d + 0x30), 0);
    if (o != NULL) {
        *(void**)o = lbl_80297AB0;
        fn_80166B58(o + 4, o);
        *(s32*)(o + 0x14) = off;
        *(s32*)(o + 0x18) = a;
        *(s32*)(o + 0x1c) = rem;
        *(u8*)(o + 0x20) = b;
        *(u8*)(o + 0x21) = 0;
    }
    *(s32*)(p + 0x1c) = 0;
    fn_80166DF4(*(void**)(p + 8), *(void**)(p + 0x10), o + 4);
    return o;
}
extern "C" u8* fn_8015F16C(u8* p, s32 a, u8 b, u8* d) {
    u8* o;
    s32 off;
    off = *(s32*)(p + 0x14) + *(s32*)(p + 0x18) + *(s32*)(p + 0x1c) - a;
    o = (u8*)fn_8015A9A8(0x24, *(void**)(d + 0x30), 0);
    if (o != NULL) {
        *(void**)o = lbl_80297AB0;
        fn_80166B58(o + 4, o);
        *(s32*)(o + 0x14) = off;
        *(s32*)(o + 0x18) = a;
        *(s32*)(o + 0x1c) = 0;
        *(u8*)(o + 0x20) = b;
        *(u8*)(o + 0x21) = 1;
    }
    *(s32*)(p + 0x1c) -= a;
    fn_80166DF4(*(void**)(p + 8), *(void**)(p + 0x10), o + 4);
    return o;
}
#pragma pop

#pragma pop
extern "C" void fn_8015F228(void) {
    fn_8015F400();
}

extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
extern "C" void OSReport(const char*, ...);
extern "C" void fn_8011C9EC(const char*, int, const char*, ...);
extern "C" u8* fn_8015F520(u8*);
extern "C" void* fn_8015F590(u8*, s16);
extern "C" void fn_801BDEE4(void*, void*, int);
extern "C" int JSUPtrList_append(void*, void*);
extern char lbl_80297AC0[];
extern char lbl_802FE250[4];
extern u8 lbl_802EE2B0[];
extern u8 lbl_802EE2A4[];
extern u8 lbl_802979D8[];
extern void* JKRHeap_sSystemHeap;
#pragma use_lmw_stmw off
extern "C" int fn_8015F248(u32 mode, u32 src, u32 dst, u32 size, void* block) {
    char* strings = lbl_80297AC0;
    void* reply;
    void** msg;
    u32 direction = mode;
    OSLockMutex(lbl_802EE2B0);
    OSLockMutex(lbl_802EE2B0);
    if ((src & 31) || (dst & 31)) {
        OSReport(strings, mode);
        OSReport(strings + 0x10, src);
        OSReport(strings + 0x20, dst);
        OSReport(strings + 0x34, size);
        fn_8011C9EC(strings + 0x44, 108, lbl_802FE250, strings + 0x58);
    }
    msg = (void**)fn_8015A9A8(8, JKRHeap_sSystemHeap, -4);
    u8* cmd = (u8*)fn_8015A9A8(0x98, JKRHeap_sSystemHeap, -4);
    if (cmd)
        cmd = fn_8015F520(cmd);
    *(u32*)(cmd + 0x40) = mode;
    *(u32*)(cmd + 0x48) = src;
    *(u32*)(cmd + 0x4c) = dst;
    *(void**)(cmd + 0x50) = block;
    *(u32*)(cmd + 0x44) = size;
    *(u32*)(cmd + 0x58) = 0;
    *(u32*)msg = 1;
    msg[1] = cmd;
    fn_801BDE1C(lbl_802979D8, msg, 1);
    if (*(u32*)(cmd + 0x58))
        JSUPtrList_append(lbl_802EE2A4, cmd + 0x20);
    OSUnlockMutex(lbl_802EE2B0);
    OSLockMutex(lbl_802EE2B0);
    fn_801BDEE4(cmd + 0x68, &reply, 1);
    fn_80166FC4(lbl_802EE2A4, cmd + 0x20);
    OSUnlockMutex(lbl_802EE2B0);
    fn_8015F590(cmd, 1);
    OSUnlockMutex(lbl_802EE2B0);
    return 1;
}
#pragma use_lmw_stmw reset
extern "C" void fn_8015F478(u8* p) {
    if (*(s32*)(p + 0x40) == 1) {
        DCInvalidateRange(*(void**)(p + 0x4c), *(u32*)(p + 0x44));
    }
    if (*(s32*)(p + 0x60) != 0) {
        if (*(s32*)(p + 0x60) == 2) {
            fn_80166650(*(void**)(p + 0x64));
        }
    } else {
        void (*fn)(void*) = *(void (**)(void*))(p + 0x58);
        if (fn) {
            fn(p);
        } else if (*(void**)(p + 0x5c)) {
            fn_801BDE1C(*(void**)(p + 0x5c), p, 0);
        } else {
            fn_801BDE1C(p + 0x68, p, 0);
        }
    }
}

extern "C" void fn_80166B58(void*, void*);
extern "C" void fn_801BDDBC(void*, void*, int);
extern "C" void JKRHeap_free(void*, int);
extern "C" void fn_80166B70(void*, int);
extern "C" void fn_801BDE1C(void*, void*, int);
extern "C" void fn_80166650(void*);
extern "C" u8* fn_8015F520(u8* p) {
    fn_80166B58(p + 0x20, p);
    fn_80166B58(p + 0x30, p);
    fn_801BDDBC(p + 0x68, p + 0x88, 1);
    *(u32*)(p + 0x58) = 0;
    *(u32*)(p + 0x5c) = 0;
    *(u32*)(p + 0x60) = 0;
    *(u32*)(p + 0x8c) = 0;
    *(u32*)(p + 0x90) = 0;
    *(u32*)(p + 0x94) = 0;
    return p;
}

extern "C" void* fn_8015F590(u8* p, s16 del) {
    if (p) {
        if (*(void**)(p + 0x8c)) {
            fn_8015AB1C(*(void**)(p + 0x8c));
        }
        if (*(void**)(p + 0x90)) {
            fn_8015AB1C(*(void**)(p + 0x90));
        }
        if (*(void**)(p + 0x94)) {
            JKRHeap_free(*(void**)(p + 0x94), 0);
        }
        if (p + 0x30) {
            fn_80166B70(p + 0x30, 0);
        }
        if (p + 0x20) {
            fn_80166B70(p + 0x20, 0);
        }
        if (del > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

