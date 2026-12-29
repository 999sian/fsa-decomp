#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8015f67c-0x8015ffac (18 functions). split_file divides it into the game's real files.

extern "C" void fn_8015AB1C(void*);
extern "C" void fn_8015D29C(void*, int);
extern char lbl_80297BD4[];
extern "C" void fn_801BDDBC(void*, void*, int);
extern "C" int fn_801BDEE4(void*, void*, int);
extern "C" struct AramStreamCommand;
extern "C" u32 fn_8015F814(AramStreamCommand*);
extern "C" void* JKRThread_construct(void*, int, int, void*);
extern "C" void fn_801C0EEC(void*);
extern "C" void* fn_8015A9A8(int, void*, int);
extern "C" void fn_8015FB6C(int, int, int);
extern "C" BOOL fn_8015F80C();
extern "C" void* fn_8015F6EC(void*, void*);
extern u32 lbl_802FF5E0;
extern void* JKRHeap_sSystemHeap;
extern int lbl_80297B40[];
extern int lbl_80297B30[];
extern "C" void* fn_8015FE40(void*);
extern "C" void fn_80166B70(void*, int);
extern "C" void fn_8015D0B8(void*, int);
extern char lbl_80297C10[];
extern void* JKRFileLoader_sCurrentVolume;
extern "C" void fn_8015FBC0(u8* param_1);
extern "C" void fn_801BDDBC(void*, void*, int);
extern "C" void fn_801BDE1C(void*, void*, int);
extern u32 lbl_802FF5E4;
extern u32 lbl_802FF5E8;
extern u32 lbl_802FF5EC;
extern char lbl_80297C10[];
struct VObj_8015FBCC {
    virtual void vf0(void);
    virtual void vf1(void);
    virtual void vf2(void);
    virtual void vf3(void);
    virtual s32 vf6(void);
    virtual s32 vf7(void);
};

extern "C" void JKRDisposer_construct(void*);
extern "C" void fn_80166B58(void*, void*);
extern "C" void* fn_8015F67C(void* param_1)
{
	if (lbl_802FF5E0 == 0) {
		void* iVar1 = fn_8015A9A8(0x7c, JKRHeap_sSystemHeap, 0);
		if (iVar1 != 0) {
			iVar1 = fn_8015F6EC(iVar1, param_1);
		}
		lbl_802FF5E0 = (u32)iVar1;
		fn_8015FB6C(0, 0, 0);
	}
	return (void*)lbl_802FF5E0;
}

extern "C" void* fn_8015F6EC(void* ptr, void* param_2)
{
	void* r31 = ptr;
	JKRThread_construct(ptr, 0x4000, 0x10, param_2);
	*(void**)r31 = &lbl_80297BD4;
	fn_801C0EEC(((void**)r31)[0xb]);
	return r31;
}

extern "C" void* fn_8015F73C(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        *(void**)param_1 = (void*)lbl_80297BD4;
        fn_8015D29C(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

struct AramStreamCommand {
    int mode;
    u32 address, size, unkC;
    void* stream;
    s32 offset;
    u32* transferred;
    void* buffer;
    u32 capacity;
    VObj_8015FBCC* heap;
    bool allocated;
};
#pragma use_lmw_stmw off
extern "C" void fn_8015F79C(void)
{
	fn_801BDDBC(lbl_80297B40, lbl_80297B30, 4);
	while (true) {
		void* local_18;
		fn_801BDEE4(lbl_80297B40, &local_18, 1);
		int iVar1 = *(int*)local_18;
		switch (iVar1) {
		case 2:
			fn_8015F814((AramStreamCommand*)local_18);
			break;
		case 1:
			fn_8015F80C();
			break;
		default:
			break;
		}
	}
}

extern "C" BOOL fn_8015F80C()
{
	return TRUE;
}

extern "C" void* fn_80159BE0(u32,int,void*);
extern "C" void* JKRHeap_alloc(void*,u32,int);
extern "C" void JKRHeap_free(void*,void*);
extern "C" void fn_8011C9EC(char*,int,char*,...);
extern "C" void fn_80167354(void*,s32,int);
extern "C" int read__14JSUInputStreamFPvl(void*,void*,s32);
extern "C" void fn_8015F248(int,void*,u32,u32,int);
extern VObj_8015FBCC* JKRHeap_sCurrentHeap;
extern char lbl_80297B60[], lbl_80297B74[];
extern char lbl_802FE258[4];
extern "C" u32 fn_8015F814(AramStreamCommand* request)
{
    AramStreamCommand* cmd = request;
    u32 capacity;
    u32 left = cmd->size;
    s32 offset = cmd->offset;
    u32 total = 0;
    u32 dst = cmd->address;
    u32 chunk;
    void* buffer = cmd->buffer;
    u32 size = cmd->capacity;
    VObj_8015FBCC* heap = cmd->heap;
    if (buffer) {
        capacity = 0x8000;
        if (size) capacity = size;
        cmd->capacity = capacity;
        cmd->allocated = false;
    } else {
        capacity = 0x8000;
        if (size) capacity = size;
        if (heap)
            cmd->buffer = buffer = fn_80159BE0(capacity, -32, heap);
        else
            cmd->buffer = buffer = JKRHeap_alloc(JKRHeap_sSystemHeap, capacity, -32);
        cmd->capacity = capacity;
        cmd->allocated = true;
    }
    if (!buffer) {
        if (!heap) JKRHeap_sCurrentHeap->vf7();
        else heap->vf7();
        fn_8011C9EC(lbl_80297B60, 172, lbl_802FE258, lbl_80297B74);
    }
    if (buffer) {
        fn_80167354(cmd->stream, offset, 0);
        while (left) {
            chunk = left;
            if (left > capacity) chunk = capacity;
            if (!read__14JSUInputStreamFPvl(cmd->stream, buffer, chunk)) {
                total = 0;
                break;
            }
            fn_8015F248(0, buffer, dst, chunk, 0);
            left -= chunk;
            total += chunk;
            dst += chunk;
            if (cmd->transferred) *cmd->transferred += chunk;
        }
        if (cmd->allocated) {
            JKRHeap_free(buffer, 0);
            cmd->allocated = false;
        }
    }
    fn_801BDE1C((u8*)cmd + 0x30, (void*)total, 0);
    return total;
}

extern "C" void* fn_8015FA08(u32 a, u32 b, u32 c, u32 d, u32* e) {
    u8* p = (u8*)fn_8015A9A8(0x5c, JKRHeap_sSystemHeap, -4);
    if (p != nullptr) {
        fn_8015FBC0(p);
    }
    *(u32*)(p + 0x0) = 2;
    *(u32*)(p + 0x4) = b;
    *(u32*)(p + 0x8) = c;
    *(u32*)(p + 0x10) = a;
    *(u32*)(p + 0x2c) = 0;
    *(u32*)(p + 0x14) = d;
    *(u32*)(p + 0x1c) = lbl_802FF5E4;
    *(u32*)(p + 0x24) = lbl_802FF5EC;
    *(u32*)(p + 0x20) = lbl_802FF5E8;
    *(u32*)(p + 0x18) = (u32)e;
    if (e != nullptr) {
        *e = 0;
    }
    fn_801BDDBC(p + 0x30, p + 0x50, 1);
    fn_801BDE1C(&lbl_80297B40, p, 1);
    return p;
}

extern "C" void* fn_8015FAD8(u8* p, s32 mode) {
    void* out;
    if (mode == 0) {
        fn_801BDEE4(p + 0x30, &out, 1);
        if (out == 0) {
            return 0;
        }
        return p;
    }
    if (fn_801BDEE4(p + 0x30, &out, 0) == 0) {
        return 0;
    }
    if (out == 0) {
        return 0;
    }
    return p;
}

extern "C" void fn_8015FB6C(int param_1, int param_2, int param_3)
{
    lbl_802FF5E4 = 0;
    lbl_802FF5E8 = 0x10000 - 0x8000;
    lbl_802FF5EC = 0;
    if ((u32)param_1 != 0) {
        lbl_802FF5E4 = ((u32)param_1 + 0x1f) & ~0x1f;
    }
    if ((u32)param_2 != 0) {
        lbl_802FF5E8 = (u32)param_2 & ~0x1f;
    }
    if ((u32)param_3 != 0) {
        if ((u32)param_1 == 0) {
            lbl_802FF5EC = param_3;
        }
    }
}

extern "C" void fn_8015FBC0(u8* param_1)
{
    param_1[0x28] = 0;
}

extern "C" s32 fn_8015FBCC(VObj_8015FBCC *param_1)
{
  s32 new_var;
  s32 iVar1;
  s32 iVar2;
  iVar1 = param_1->vf6();
  new_var = iVar1;
  iVar2 = param_1->vf7();
  return new_var - iVar2;
}

extern "C" void* fn_8015FC28(u32* param_1)
{
    JKRDisposer_construct(param_1);
    *param_1 = (u32)lbl_80297C10;
    fn_80166B58(param_1 + 6, param_1);
    param_1[10] = 0;
    param_1[11] = 0;
    param_1[13] = 0;
    return param_1;
}

extern "C" void* fn_8015FC80(u8* p, s16 del) {
    if (p != 0) {
        *(void**)p = lbl_80297C10;
        if (JKRFileLoader_sCurrentVolume == p) {
            JKRFileLoader_sCurrentVolume = 0;
        }
        if (p + 0x18) {
            fn_80166B70(p + 0x18, 0);
        }
        fn_8015D0B8(p, 0);
        if (del > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_8015FD0C(u8* p) {
    u32 n = *(u32*)(p + 0x34);
    if (n != 0) {
        u32 m = n - 1;
        *(u32*)(p + 0x34) = m;
        if (m == 0) {
            if (p != 0) {
                void** vt = *(void***)p;
                ((void (*)(void*, s32))vt[2])(p, 1);
            }
        }
    }
}

extern "C" u32 fn_8015FD5C(u32 param_1) {
    u32 local = param_1;
    void* obj = fn_8015FE40(&local);
    if (obj == 0) {
        return 0;
    }
    return ((u32 (*)(void*, u32))(*(void***)obj)[5])(obj, local);
}

extern "C" s32 fn_8015FDA8(u32 param_1, void* param_2) {
    s32 ret = 0;
    void** node;
    if (param_2 != 0) {
        return ((s32 (*)(void*, s32, u32))(*(void***)param_2)[6])(param_2, 0, param_1);
    }
    for (node = *(void***)JKRHeap_sSystemHeap; node != 0; node = (void**)node[3]) {
    }
    return ret;
}

extern "C" int fn_801E6578(void* a, void* b);
extern "C" void* fn_8015FECC(void* a, int b);
extern char JKRFileLoader_sVolumeList[];
extern "C" void* fn_8015FE40(void* param_1) {
    char buf[0x110];
    void** node;
    char* s;

    s = *(char**)param_1;
    if (*s != '/') {
        return JKRFileLoader_sCurrentVolume;
    }
    *(void**)param_1 = fn_8015FECC(buf, 0x101);
    for (node = *(void***)JKRFileLoader_sVolumeList; node != 0; node = (void**)node[3]) {
        if (fn_801E6578(buf, ((void**)node[0])[0x28 / 4]) == 0) {
            return node[0];
        }
    }
    return 0;
}

