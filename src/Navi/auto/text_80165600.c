#include "dolphin/os/OSFastCast.h"
#include "types.h"
#include "JSystem/JSupport/JSUStream.h"
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
typedef void (*VirtualMethod0)(void*, s16);
typedef void (*DispatchFn)(void*, void*, int, void*, void*);
struct AramLoadCommand {
    u8 link[0x28];
    u8* file;
    u32 address;
    u8* block;
    int expand;
    void (*callback)(void*);
    u32 offset;
    u32 limit;
    u32* transferred;
    u8 unk48[8];
    s32 result;
};
extern "C" u8 lbl_802FE3A0;
extern "C" void fn_801CBA20(void);

// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80165600-0x801663e0 (14 functions). split_file divides it into the game's real files.

extern "C" void fn_80164484(void* p);
extern "C" u8 fn_80164728(u8* p, u32 r4);
extern "C" void fn_801645A8(void* p, s32 n);
extern "C" s32 fn_80165C24(void* p, s32 n);
extern "C" void* fn_80165D44(void* p, s16 n);
extern "C" void fn_8015F248(s32 a, u32 b, u32 c, u32 d, s32 e);
extern "C" s32 fn_801656F8(void* a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern "C" void* fn_8016579C(void* a, void* b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern u32 lbl_802FF654;
extern u32 lbl_802FF65C;
extern "C" void fn_8015AB1C(void* ptr);
extern "C" void fn_80166C08(void*, int);
typedef void (*VirtualMethod0)(void*, s16);
extern "C" void* fn_80165600(void* param_1, s16 param_2) {
    if (param_1) {
        fn_80166C08(param_1, 0);
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

#pragma use_lmw_stmw off
extern "C" s32 fn_80165654(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    u8 buf[0x100];
    s32 result;
    fn_80164484(buf);
    if (fn_80164728(buf, a) == 0) {
        fn_801645A8(buf, -1);
        return 0;
    }
    result = fn_801656F8(buf, b, c, d, e, f);
    fn_801645A8(buf, -1);
    return result;
}
#pragma use_lmw_stmw on

extern "C" s32 fn_801656F8(void* a, u32 b, u32 c, u32 d, u32 e, u32 f) {
    void* obj = fn_8016579C(a, (void*)b, c, 0, d, e, f);
    s32 result;
    fn_80165C24(obj, 0);
    if (*(s32*)((u8*)obj + 0x48) < 0) {
        fn_80165D44(obj, 1);
        return 0;
    }
    if (b != 0) {
        fn_80165D44(obj, 1);
        return -1;
    }
    result = *(s32*)((u8*)obj + 0x30);
    fn_80165D44(obj, 1);
    return result;
}

struct VObj_80165D44 {
    virtual void v0(s32 mode);
};

extern "C" void* fn_8015A9A8(int, void*, int);
extern "C" void* JKRHeap_sSystemHeap;
extern "C" void* fn_80165D04(void* p);
extern "C" s32 fn_80165850(void* p);
extern "C" void fn_80164484(void* p);
extern "C" u8 fn_80164728(u8* p, u32 r4);
extern "C" void fn_801645A8(void* p, s32 n);
extern "C" void fn_8015F248(s32 a, u32 b, u32 c, u32 d, s32 e);
extern "C" s32 fn_801656F8(void* a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern "C" void* fn_8016579C(void* a, void* b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern u32 lbl_802FF654;
extern u32 lbl_802FF65C;
#pragma push
#pragma use_lmw_stmw off
extern "C" void* fn_8016579C(void* a, void* b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    void* p = fn_8015A9A8(0x54, JKRHeap_sSystemHeap, -4);
    if (p != nullptr) {
        p = fn_80165D04(p);
        *(void**)((u8*)p + 0x28) = a;
        *(void**)((u8*)p + 0x2c) = b;
        *(u32*)((u8*)p + 0x30) = 0;
        *(u32*)((u8*)p + 0x34) = c;
        *(u32*)((u8*)p + 0x38) = d;
        *(u32*)((u8*)p + 0x3c) = e;
        *(u32*)((u8*)p + 0x40) = f;
        *(u32*)((u8*)p + 0x44) = g;
        if (fn_80165850(p) == 0) {
            fn_80165D44(p, 1);
            return nullptr;
        }
    }
    return p;
}

extern "C" void OSLockMutex(void*);
extern "C" void OSUnlockMutex(void*);
extern "C" void* OSGetCurrentThread();
extern "C" void* fn_801675D4(void*, void*);
extern "C" s32 DVDReadPrio(void*, void*, int, int, int);
extern "C" void DCInvalidateRange(void*, u32);
extern "C" int fn_80166A54(void*);
extern "C" u8* fn_8015EC90(void*, u32, int);
extern "C" s32 fn_8015FA08(void*, u32, u32, u32, u32*);
extern "C" void fn_80165DD0(void*, u32, u32, u32, u32, int, u32*);
extern "C" void JSUPtrList_append(void*, void*);
extern u8 lbl_802EE334[];
extern u8* lbl_802FF5A0;
#pragma opt_propagation off
extern "C" s32 fn_80165850(void* p) {
    void* stream;
    u32 size;
    u8 ok = 1;
    u8* file = ((AramLoadCommand*)p)->file;
    int compression = 0;
    u32 expanded;
    OSLockMutex(file + 0x34);
    if (((AramLoadCommand*)p)->transferred) *((AramLoadCommand*)p)->transferred = 0;
    if (*(void**)(file+0x50)) {
        ok = 0;
    } else {
        *(void**)(file+0x50) = OSGetCurrentThread();
        stream = fn_8015A9A8(16, JKRHeap_sSystemHeap, -4);
        if (stream) stream = fn_801675D4(stream, file);
        *(void**)(file+0x54) = stream;
        u32 length = ((JKRFile*)file)->getFileSize();
        if (((AramLoadCommand*)p)->limit && length > ((AramLoadCommand*)p)->limit) length = ((AramLoadCommand*)p)->limit;
        size = (length+31)&~31;
        if (((AramLoadCommand*)p)->expand == 1) {
            u8 buf[64];
            u8* header = (u8*)(((u32)buf+31)&~31);
            for (;;) {
                if (DVDReadPrio(file+0x5c, header, 32, 0, 2) >= 0) break;
                if (!lbl_802FE3A0) {
                    delete (JSUInputStream*)stream;
                    return 0;
                }
                fn_801CBA20();
            }
            DCInvalidateRange(header, 32);
            int kind = fn_80166A54(header);
            if (kind == 3) kind = 0;
            compression = kind;
            u32 unpacked = (header[4]<<24)|(header[5]<<16)|(header[6]<<8)|header[7];
            expanded = unpacked;
            if (((AramLoadCommand*)p)->limit && unpacked > ((AramLoadCommand*)p)->limit) expanded = ((AramLoadCommand*)p)->limit;
        }
        if (!compression) ((AramLoadCommand*)p)->expand = 0;
        if (((AramLoadCommand*)p)->expand == 1) {
            if (!((AramLoadCommand*)p)->address && !((AramLoadCommand*)p)->block) {
                ((AramLoadCommand*)p)->block = fn_8015EC90(*(void**)(lbl_802FF5A0+0x94), expanded, 0);
                if (((AramLoadCommand*)p)->block) ((AramLoadCommand*)p)->address = *(u32*)(((AramLoadCommand*)p)->block+0x14);
                *(void**)(file+0x4c) = ((AramLoadCommand*)p)->block;
            }
            if (((AramLoadCommand*)p)->block) ((AramLoadCommand*)p)->address = *(u32*)(((AramLoadCommand*)p)->block+0x14);
            if (!((AramLoadCommand*)p)->address) {
                *(void**)(file+0x50) = 0;
                return 0;
            }
        } else {
            if (!((AramLoadCommand*)p)->address && !((AramLoadCommand*)p)->block) {
                ((AramLoadCommand*)p)->block = fn_8015EC90(*(void**)(lbl_802FF5A0+0x94), size, 0);
            }
            if (((AramLoadCommand*)p)->block) ((AramLoadCommand*)p)->address = *(u32*)(((AramLoadCommand*)p)->block+0x14);
            if (!((AramLoadCommand*)p)->address) {
                *(void**)(file+0x50) = 0;
                return 0;
            }
        }
        if (compression == 0) {
            ((AramLoadCommand*)p)->result = fn_8015FA08(stream, ((AramLoadCommand*)p)->address, size-((AramLoadCommand*)p)->offset, ((AramLoadCommand*)p)->offset, ((AramLoadCommand*)p)->transferred);
        } else if (compression == 1) {
            ((AramLoadCommand*)p)->result = fn_8015FA08(stream, ((AramLoadCommand*)p)->address, size-((AramLoadCommand*)p)->offset, ((AramLoadCommand*)p)->offset, ((AramLoadCommand*)p)->transferred);
        } else if (compression == 2) {
            ((AramLoadCommand*)p)->result = 0;
            fn_80165DD0(((AramLoadCommand*)p)->file, ((AramLoadCommand*)p)->address, size, expanded, ((AramLoadCommand*)p)->offset, 0, ((AramLoadCommand*)p)->transferred);
        }
        if (!((AramLoadCommand*)p)->callback) JSUPtrList_append(lbl_802EE334, ((AramLoadCommand*)p));
        else ((AramLoadCommand*)p)->callback(((AramLoadCommand*)p));
    }
    OSUnlockMutex(file+0x34);
    return ok == 1 ? (s32)((AramLoadCommand*)p) : 0;
}
#pragma opt_propagation reset
extern char lbl_8029836C[];
extern "C" void fn_80167074(void*, int);
extern char lbl_802984EC[];
extern "C" void* fn_80165BB4(void** param_1, s16 param_2) {
    if (param_1 != nullptr) {
        param_1[0] = (void*)lbl_802984EC;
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

extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BE47C(void*);
extern "C" s32 fn_8015FAD8(void*, s32);
extern "C" void fn_80166FC4(void*, void*);
extern "C" u8 lbl_802EE334[];
extern "C" s32 fn_80165C24(void* p, s32 n) {
    u8* owner = *(u8**)((u8*)p + 0x28);
    fn_801BE3A0(owner + 0x34);
    void* h = *(void**)((u8*)p + 0x50);
    if (h != nullptr) {
        u32 r = fn_8015FAD8(h, n);
        *(s32*)((u8*)p + 0x48) = -(r == 0);
        if (n != 0 && r == 0) {
            fn_801BE47C(owner + 0x34);
            return 0;
        }
    }
    fn_80166FC4(lbl_802EE334, p);
    if (*(void**)((u8*)p + 0x50) != nullptr) {
        fn_8015AB1C(*(void**)((u8*)p + 0x50));
    }
    VObj_80165D44* obj = *(VObj_80165D44**)(owner + 0x54);
    if (obj != nullptr) {
        obj->v0(1);
    }
    *(u32*)(owner + 0x50) = 0;
    fn_801BE47C(owner + 0x34);
    return 1;
}

extern "C" void fn_80166B58(void* param_1, void* param_2);
extern "C" void fn_80166B70(void* param_1, s32 param_2);
extern "C" void fn_8015AB1C(void* param_1);
extern "C" void* fn_80165D04(void* param_1) {
    fn_80166B58(param_1, param_1);
    *(s32*)((u8*)param_1 + 0x48) = 0;
    *(u8*)((u8*)param_1 + 0x4c) = 0;
    return param_1;
}

extern "C" void* fn_80165D44(void* param_1, s16 param_2) {
    if (param_1 != nullptr) {
        if (*((u8*)param_1 + 0x4c) == 1) {
            VObj_80165D44* obj = *(VObj_80165D44**)((u8*)param_1 + 0x28);
            if (obj != nullptr) {
                obj->v0(1);
            }
        }
        if (param_1 != nullptr) {
            fn_80166B70(param_1, 0);
        }
        if (param_2 > 0) {
            fn_8015AB1C(param_1);
        }
    }
    return param_1;
}

extern s32 lbl_802FF668, lbl_802FF664;
extern "C" void* fn_8016628C(void*);
extern "C" s32 fn_80166378(u32);
extern u32 lbl_802FF648, lbl_802FF64C, lbl_802FF650, lbl_802FF658;
extern u32 lbl_802FF670, lbl_802FF674, lbl_802FF678;
extern u32* lbl_802FF680;
#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80165F50(u8* src, u32 dst) {
    u32 end;
    u8* ref;
    int bits = 0;
    int flags = 0;
    int length;
    u32 written = 0;
    u32 address = dst;
    if (src[0] != 'Y' || src[1] != 'a' || src[2] != 'z' || src[3] != '0')
        return -1;
    end = dst + (*(u32*)(src+4) - lbl_802FF670);
    if (end > dst + lbl_802FF678) end = dst + lbl_802FF678;
    src += 16;
    do {
        if (!bits) {
            if ((u32)src > (u32)lbl_802FF668 && (u32)lbl_802FF664 > 0)
                src = (u8*)fn_8016628C(src);
            flags = *src++;
            bits = 8;
        }
        if (flags & 128) {
            if (lbl_802FF674 >= lbl_802FF670) {
                *(u8*)lbl_802FF65C++ = *src;
                dst++;
                written++;
                if (lbl_802FF65C == lbl_802FF658)
                    address += fn_80166378(address);
                if (dst == end) break;
            }
            *(u8*)lbl_802FF650++ = *src;
            if (lbl_802FF650 == lbl_802FF64C)
                lbl_802FF650 = lbl_802FF648;
            src++;
            lbl_802FF674++;
        } else {
            int first = src[0];
            length = first >> 4;
            int distance = ((first & 15) << 8) | src[1];
            src += 2;
            ref = (u8*)lbl_802FF650 - distance - 1;
            if ((u32)ref < lbl_802FF648) ref += lbl_802FF64C - lbl_802FF648;
            if (length == 0) length = *src++ + 18;
            else length += 2;
            do {
                if (lbl_802FF674 >= lbl_802FF670) {
                    *(u8*)lbl_802FF65C++ = *ref;
                    dst++;
                    written++;
                    if (lbl_802FF65C == lbl_802FF658)
                        address += fn_80166378(address);
                    if (dst == end) break;
                }
                *(u8*)lbl_802FF650++ = *ref;
                if (lbl_802FF650 == lbl_802FF64C)
                    lbl_802FF650 = lbl_802FF648;
                ref++;
                if ((u32)ref == lbl_802FF64C) ref = (u8*)lbl_802FF648;
                lbl_802FF674++;
            } while (--length);
        }
        flags <<= 1;
        bits--;
    } while (dst < end);
    fn_80166378(address);
    *lbl_802FF680 = written;
    return 0;
}
#pragma pop

extern "C" s32 lbl_802FF640;
extern "C" s32 lbl_802FF644;
extern "C" s32 lbl_802FF660;
extern "C" s32 lbl_802FF664;
extern "C" s32 lbl_802FF668;
extern "C" void* lbl_802FF66C;
extern "C" u8 lbl_802FE3A0;
extern "C" s32 fn_801C806C(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void fn_801CBA20(void);
extern "C" s32 fn_801661D8(void) {
    s32 var_r30;
    s32 var_r31;
    s32 a = lbl_802FF644;
    s32 b = lbl_802FF640;
    s32 c;

    lbl_802FF668 = a - 0x19;
    c = lbl_802FF664;
    var_r30 = b;
    var_r31 = a - b;
    if ((u32)c < (u32)var_r31) {
        var_r31 = c;
    }
    for (;;) {
        s32 result = fn_801C806C((u8*)lbl_802FF66C + 0x5c, var_r30, var_r31, 0, 2);
        if (result >= 0) {
            break;
        }
        if (lbl_802FE3A0 == 0) {
            return 0;
        }
        fn_801CBA20();
    }
    lbl_802FF660 += var_r31;
    lbl_802FF664 -= var_r31;
    return var_r30;
}

extern "C" void* fn_8016628C(void* src) {
  void* dst;
  s32 len;
  s32 rem;
  s32 ret;
  s32 end;

  len = lbl_802FF644 - (s32)src;
  if (len & 0x1f) {
    dst = (void*)(lbl_802FF640 + 0x20 - (len & 0x1f));
  } else {
    dst = (void*)lbl_802FF640;
  }
  memcpy(dst, src, len);
  end = (s32)dst + len;
  rem = lbl_802FF644 - end;
  if ((u32)rem > (u32)lbl_802FF664) {
    rem = lbl_802FF664;
  }
  for (;;) {
    ret = fn_801C806C((u8*)lbl_802FF66C + 0x5c, end, rem, lbl_802FF660, 2);
    if (ret >= 0) {
      break;
    }
    if (lbl_802FE3A0 == 0) {
      return (void*)0;
    }
    fn_801CBA20();
  }
  lbl_802FF660 += rem;
  lbl_802FF664 -= rem;
  if (lbl_802FF664 == 0) {
    lbl_802FF668 = end + rem;
  }
  return dst;
}

extern "C" s32 fn_80166378(u32 a) {
    s32 size;
    if (lbl_802FF65C == lbl_802FF654) {
        return 0;
    }
    size = (lbl_802FF65C - lbl_802FF654 + 0x1f) & ~0x1f;
    fn_8015F248(0, lbl_802FF654, a, size, 0);
    lbl_802FF65C = lbl_802FF654;
    return size;
}

