#include "types.h"
#include <dolphin/os/OSContext.h>
extern "C" u32 OSGetTick(void);
extern "C" void fn_8013FE08(s32, s32);
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8013edb8-0x80140b80 (37 functions). split_file divides it into the game's real files.

extern s32 lbl_802FF388;
extern u8 lbl_802C6A80[];
extern u8 lbl_802C6980[];
extern u8 lbl_80293868[];
extern u8 lbl_80293878[];
extern char lbl_80293C28[];
extern char lbl_80293C34[];
extern "C" void fn_80007AB8(const char*, int, const char*, ...);
extern "C" void fn_8013F620(s32, s32);
extern "C" void OSInitAlarm(void);
extern "C" void OSInitThreadQueue(void* queue);
extern "C" void OSRegisterResetFunction(void* info);
extern "C" void DSPInit(void);
extern "C" void DSPSendMailToDSP(u32 v);
extern "C" u32 DSPCheckMailToDSP(void);
extern "C" void fn_801404EC(void);
extern "C" void fn_8013EDB8(s32 idx);
extern "C" s32 fn_80140520(s32 idx);
extern "C" s32 fn_801406B0(s32 idx, s32 a, s32 b, void (*cb)(s32));
extern "C" s32 fn_8013F21C(s32 idx, s32 color, s32 speed, u8* program, s32 length, u8* status, void (*callback)(void));
extern "C" s32 fn_8013F0A8(s32 idx, u8* percent);
extern "C" void fn_8013F358(s32 idx, s32 r);
extern "C" void fn_8013F400(s32 idx, s32 r);
extern "C" void fn_8013F4D0(s32 idx, s32 r);
extern "C" void fn_801408CC(void* p);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_80140060(s32 idx, s32 param_2);
extern "C" s32 fn_801402B8(s32 idx, void* param_2, s32 param_3, s32 param_4);
struct NaviNode {
    NaviNode* next;
    NaviNode* prev;
    u8 pad8[4];
    s32 key;
    u8 type;
    u8 slot;
};
extern NaviNode* lbl_802FF394;
extern u8* lbl_802FF390;
extern "C" void fn_8013EDB8(s32 idx) {
    u8* b = lbl_802C6A80 + (idx << 8);
    if (*(s32*)(b + 0x20) != 0) {
        return;
    }
    if (b[5] != 0 || b[6] != 4) {
        *(s32*)(b + 0x20) = 1;
    } else {
        u8* p = *(u8**)(b + 0x14);
        *p = b[7] & 0x3a;
    }
}

void fn_8013EE0C(void)
{
    s32 i = 0;
    u32 ticks = *(u32*)0x800000F8 / 500000;
    u8* p = lbl_802C6A80;
    u8* q = lbl_802C6980;
    do {
        *(u32*)(p + 0x34) = (ticks * 0x3c) >> 3;
        *(u32*)(p + 0x30) = 0;
        OSInitThreadQueue(p + 0x24);
        i++;
        *(u8**)(p + 0xf8) = q;
        p += 0x100;
        q += 0x40;
    } while (i < 4);
    OSInitAlarm();
    DSPInit();
    lbl_802FF388 = 0;
    OSRegisterResetFunction(lbl_80293868);
}

#pragma dont_inline on
extern "C" s32 fn_8013EEB0(s32 idx, s32 a, s32 b) {
    u8* p = lbl_802C6A80 + (idx << 8);
    if (*(s32*)(p + 0x1c) != 0) {
        return 2;
    }
    p[0] = 0;
    *(s32*)(p + 0x14) = a;
    *(s32*)(p + 0x1c) = b;
    return fn_801406B0(idx, 1, 3, fn_8013EDB8);
}

#pragma dont_inline reset

extern "C" s32 fn_8013EF14(s32 idx, s32 param_2) {
    u8* s = lbl_802C6A80 + (idx << 8);
    s32 r;
    if (*(u32*)(s + 0x1c) != 0) {
        return 2;
    }
    s[0] = 0;
    *(s32*)(s + 0x14) = param_2;
    *(void**)(s + 0x1c) = (void*)fn_801404EC;
    r = fn_801406B0(idx, 1, 3, fn_8013EDB8);
    if (r == 0) {
        r = fn_80140520(idx);
    }
    return r;
}

extern "C" s32 fn_8013EFA4(s32 idx, s32 param_2, s32 param_3) {
    u8* s = lbl_802C6A80 + (idx << 8);
    if (*(u32*)(s + 0x1c) != 0) {
        return 2;
    }
    s[0] = 0xff;
    *(s32*)(s + 0x14) = param_2;
    *(s32*)(s + 0x1c) = param_3;
    return fn_801406B0(idx, 1, 3, fn_8013EDB8);
}

extern "C" s32 fn_8013F008(s32 idx, s32 param_2) {
    u8* s = lbl_802C6A80 + (idx << 8);
    s32 r;
    if (*(u32*)(s + 0x1c) != 0) {
        return 2;
    }
    s[0] = 0xff;
    *(s32*)(s + 0x14) = param_2;
    *(void**)(s + 0x1c) = (void*)fn_801404EC;
    r = fn_801406B0(idx, 1, 3, fn_8013EDB8);
    if (r == 0) {
        r = fn_80140520(idx);
    }
    return r;
}

extern "C" s32 fn_8013F098(void) {
    return lbl_802FF388 = 1;
}

extern "C" int OSDisableInterrupts(void);
extern "C" int OSRestoreInterrupts(int);
extern "C" s64 OSGetTime(void);
extern "C" s32 fn_8013F0A8(s32 idx, u8* percent) {
    u8* b = lbl_802C6A80 + (idx << 8);
    u8* p = b + 0x40;
    int enabled = OSDisableInterrupts();
    s32 result;
    if (*(void**)(p + 0x14)) {
        result = 2;
        u8 progress = *(s32*)(p + 0x34) * 100 / *(s32*)(p + 0x64);
        if (*(s64*)(p + 0x28)) {
            s64 elapsed = OSGetTime() - *(s64*)(p + 0x28);
            if (elapsed / (*(u32*)0x800000F8 / 4 / 1000) < 5500) {
                progress = progress * elapsed / ((s64)(*(u32*)0x800000F8 / 4 / 1000) * 5500);
            }
            if (progress >= 100) progress = 100;
        }
        if (percent) *percent = progress;
    } else if (*(void**)(b + 0x1c)) {
        result = 2;
    } else {
        result = 0;
    }
    OSRestoreInterrupts(enabled);
    return result;
}

extern "C" s32 fn_8013F21C(s32 idx, s32 color, s32 speed, u8* program, s32 length, u8* status, void (*callback)(void)) {
    s32 ret;
    u8* p = lbl_802C6A80 + (idx << 8) + 0x40;
    u8 percent;

    if (idx & ~3) {
        return 4;
    }
    if (length == 0 || 0x40000 < length) {
        return 4;
    }
    if (speed < -4 || speed > 4) {
        return 4;
    }
    if (color < 0 || color > 6) {
        return 4;
    }
    if (!(program[0xac] * program[0xad] * program[0xae] * program[0xaf])) {
        return 4;
    }
    ret = fn_8013F0A8(idx, &percent);
    if (ret != 0) {
        return ret;
    }
    *(s32*)p = color;
    *(s32*)(p + 4) = speed;
    *(u8**)(p + 8) = program;
    *(s32*)(p + 0xc) = length;
    *(u8**)(p + 0x10) = status;
    *(void (**)(void))(p + 0x14) = callback;
    *(s32*)(p + 0x34) = ((volatile u8*)lbl_80293878)[8];
    ret = fn_8013EEB0(idx, *(s32*)(p + 0x10), (s32)fn_8013F358);
    if (ret != 0) {
        *(s32*)(p + 0x14) = 0;
    }
    return ret;
}

extern "C" void fn_8013F358(s32 idx, s32 r) {
    u8* base = lbl_802C6A80 + (idx << 8);
    u8* p = base + 0x40;
    if (r == 0) {
        r = fn_8013EFA4(idx, *(s32*)(p + 0x10), (s32)fn_8013F400);
        if (r == 0) {
            goto end;
        }
    }
    *(s32*)(p + 0x2c) = 0;
    *(s32*)(p + 0x28) = 0;
    void (*cb)(s32, s32) = *(void (**)(s32, s32))(p + 0x14);
    if (cb != 0) {
        *(s32*)(p + 0x14) = 0;
        cb(idx, r);
    }
end:
    *(s32*)(base + 0x20) = r;
}

extern "C" void fn_8013F400(s32 idx, s32 r) {
    u8* s = lbl_802C6A80 + (idx << 8);
    u8* p = s + 0x40;
    if (r == 0 && **(u8**)(p + 0x10) != lbl_80293878[0x25]) {
        r = 3;
    }
    if (r == 0) {
        r = fn_8013EEB0(idx, *(s32*)(p + 0x10), (s32)fn_8013F4D0);
        if (r == 0) {
            goto end;
        }
    }
    *(s32*)(p + 0x2c) = 0;
    *(s32*)(p + 0x28) = 0;
    void (*cb)(s32, s32) = *(void (**)(s32, s32))(p + 0x14);
    if (cb != 0) {
        *(s32*)(p + 0x14) = 0;
        cb(idx, r);
    }
end:
    *(s32*)(s + 0x20) = r;
}

extern "C" s32 fn_80140188(s32 idx, void* p, s32 a, void (*cb)(s32, s32));
extern "C" void fn_8013F5A0(s32 idx, s32 r);
extern "C" void fn_8013F4D0(s32 idx, s32 r) {
    u8* s = lbl_802C6A80 + (idx << 8);
    u8* p = s + 0x40;
    if (r == 0 && **(u8**)(p + 0x10) != lbl_80293878[0]) {
        r = 3;
    }
    if (r == 0) {
        r = fn_80140188(idx, p + 0x18, *(s32*)(p + 0x10), fn_8013F5A0);
        if (r == 0) {
            goto end;
        }
    }
    *(s32*)(p + 0x2c) = 0;
    *(s32*)(p + 0x28) = 0;
    void* cb = *(void**)(p + 0x14);
    if (cb != 0) {
        *(s32*)(p + 0x14) = 0;
        ((void (*)(s32, s32))cb)(idx, r);
    }
end:
    *(s32*)(s + 0x20) = r;
}

extern "C" void fn_8013F5A0(s32 idx, s32 param_2) {
    u8* s = lbl_802C6A80 + (idx << 8);
    u8* t = s + 0x40;
    void (*cb)(s32);
    if (param_2 == 0) {
        *(u8*)(*(u8**)(t + 0x10)) = 0;
        *(s32*)(t + 0x2c) = 0;
        *(s32*)(t + 0x28) = 0;
        cb = *(void (**)(s32))(t + 0x14);
        if (cb != 0) {
            *(s32*)(t + 0x14) = 0;
            cb(param_2);
        }
    } else {
        fn_801408CC(t + 0x18);
    }
    *(s32*)(s + 0x20) = param_2;
}

extern "C" void fn_8013F7FC(s32, s32);
#pragma push
#pragma scheduling off
extern "C" void fn_8013F620(s32 idx, s32 result) {
    u8* table = lbl_80293878;
    u8* channel = lbl_802C6A80 + (idx << 8);
    u8* p = channel + 0x40;
    if (!result) {
        *(u32*)(p + 0x58) = (*(u32**)(channel + 0xf8))[8];
        *(s32*)(p + 0x5c) = (*(s32**)(channel + 0xf8))[9];
        if (!p[0x1b] || !p[0x1a] || !(*(u32*)(p + 0x58) & (table[5] << 9)) ||
            !p[0x19] || !(*(u32*)(p + 0x58) >> 15) || !p[0x18]) {
            result = 3;
        } else {
            *(s32*)(p + 0x20) = ~table[0x24] & (*(s32*)(p + 0xc) + table[0x24]);
            s32 minSize = table[0x14] << table[0x21];
            if (*(s32*)(p + 0x20) < minSize) *(s32*)(p + 0x20) = minSize;
            *(s32*)(p + 0x64) = *(s32*)(p + 0x20);
            *(s32*)(p + 0x20) -= minSize;
            *(s32*)(p + 0x20) >>= table[0x20];
            p[0x1c] = *(s32*)(p + 0x5c);
            p[0x1d] = *(s32*)(p + 0x5c) >> 8;
            p[0x1f] = *(s32*)(p + 0x5c) >> 24;
            p[0x1e] = *(s32*)(p + 0x5c) >> 16;
            *(s32*)(p + 0x38) = (table[0x26] + 1) << table[0x22];
            *(s32*)(p + 0x34) = table[8];
            *(s64*)(p + 0x28) = OSGetTime();
            *(s32*)(p + 0x30) = 1;
            result = fn_801402B8(idx, p + 0x1c, *(s32*)(p + 0x10), (s32)fn_8013F7FC);
        }
    }
    if (result) {
        *(s64*)(p + 0x28) = 0;
        void (*cb)(s32, s32) = *(void (**)(s32, s32))(p + 0x14);
        if (cb) {
            *(s32*)(p + 0x14) = 0;
            cb(idx, result);
        }
    }
    *(s32*)(channel + 0x20) = result;
}
#pragma pop
extern "C" void fn_8013FC94(s32 idx, s32 result) {
    u8* b = lbl_802C6A80 + (idx << 8);
    u8* p = b + 0x40;
    if (!result) {
        for ((*(int*)(p + 0x20)) = 0x21; (*(int*)(p + 0x20)) < 0x24; (*(int*)(p + 0x20))++) {
            result = ((p[0x18] ^ ((u32*)p + 15)[lbl_80293878[*(int*)(p + 0x20)]]) |
                      ((p[0x19] ^ (((u32*)p + 15)[lbl_80293878[*(int*)(p + 0x20)]] >> 8)) |
                       ((p[0x1a] ^ (((u32*)p + 15)[lbl_80293878[*(int*)(p + 0x20)]] >> 16)) |
                        (p[0x1b] ^ (((u32*)p + 15)[lbl_80293878[*(int*)(p + 0x20)]] >> 24))))) << 24;
            if (!result) break;
        }
        if (result) {
            result = 3;
        } else {
            *(u32*)(p + 0x24) = OSGetTick();
            result = fn_8013EEB0(idx, *(s32*)(p + 0x10), (s32)fn_8013FE08);
        }
    }
    if (result) {
        *(u32*)(p + 0x2c) = 0;
        *(u32*)(p + 0x28) = 0;
        void (*cb)(s32, s32) = *(void (**)(s32, s32))(p + 0x14);
        if (cb) {
            *(s32*)(p + 0x14) = 0;
            cb(idx, result);
        }
    }
    *(s32*)(b + 0x20) = result;
}

extern "C" void fn_8013FF64(s32, s32);
extern "C" u32 OSGetTick(void);
extern "C" s64 fn_80140724(s32, s64);
extern "C" void fn_8013FE08(s32 idx, s32 result) {
    u8* b = lbl_802C6A80 + (idx << 8);
    u8* p = b + 0x40;
    if (!result) {
        u32 elapsed = OSGetTick() - *(unsigned int*)(p + 0x24);
        u32 clock = *(unsigned int*)0x800000F8 / 4;
        if (clock * 10 <= elapsed) {
            result = 3;
        } else if (**(u8**)(p + 0x10) & 0x32) {
            result = 3;
        } else if (**(u8**)(p + 0x10) != 8) {
            result = fn_8013EEB0(idx, *(s32*)(p + 0x10), (s32)fn_8013FE08);
        } else {
            fn_80140724(idx, (clock / 1000) * 8);
            result = fn_80140188(idx, p + 0x18, *(s32*)(p + 0x10), fn_8013FF64);
            fn_80140724(idx, (*(unsigned int*)0x800000F8 / 4 / 125000) * 60 / 8);
        }
    }
    if (result) {
        *(s64*)(p + 0x28) = 0;
        void (*cb)(s32, s32) = *(void (**)(s32, s32))(p + 0x14);
        if (cb) {
            *(s32*)(p + 0x14) = 0;
            cb(idx, result);
        }
    }
    *(s32*)(b + 0x20) = result;
}

extern "C" void fn_8013FF64(s32 idx, s32 param_2) {
    u8* s = lbl_802C6A80 + (idx << 8);
    u8* t = s + 0x40;
    s32 r = param_2;
    if (r == 0) {
        u32 v = *(u32*)(t + 0x60);
        if ((((t[0x18] ^ v) | ((t[0x19] ^ (v >> 8)) | ((t[0x1a] ^ (v >> 16)) | (t[0x1b] ^ (v >> 24))))) << 24) != 0) {
            r = 3;
        } else {
            r = fn_801402B8(idx, t + 0x18, *(s32*)(t + 0x10), (s32)fn_80140060);
        }
    }
    if (r != 0) {
        void* cb;
        *(s32*)(t + 0x2c) = 0;
        *(s32*)(t + 0x28) = 0;
        cb = *(void**)(t + 0x14);
        if (cb != 0) {
            *(s32*)(t + 0x14) = 0;
            ((void (*)(s32, s32))cb)(idx, r);
        }
    }
    *(s32*)(s + 0x20) = r;
}

extern "C" void fn_80140060(s32 idx, s32 param_2) {
    u8* s = lbl_802C6A80 + (idx << 8);
    u8* t = s + 0x40;
    void (*cb)(s32);
    if (param_2 == 0) {
        *(u8*)(*(u8**)(t + 0x10)) = 0;
        *(s32*)(t + 0x2c) = 0;
        *(s32*)(t + 0x28) = 0;
        cb = *(void (**)(s32))(t + 0x14);
        if (cb != 0) {
            *(s32*)(t + 0x14) = 0;
            cb(param_2);
        }
    }
    *(s32*)(s + 0x20) = param_2;
}

extern "C" s32 fn_801400E0(s32 idx, s32 color, s32 speed, u8* program, s32 length, u8* status) {
    s32 ret = fn_8013F21C(idx, color, speed, program, length, status, fn_801404EC);
    if (ret != 0) {
        return ret;
    }
    return fn_80140520(idx);
}

extern "C" void fn_80140128(s32 idx) {
    u8* s = lbl_802C6A80 + (idx << 8);
    if (*(s32*)(s + 0x20) == 0) {
        memcpy(*(void**)(s + 0x18), s + 5, 4);
        *(u8*)(*(u8**)(s + 0x14)) = s[9] & 0x3a;
    }
}

extern "C" s32 fn_801401F4(s32 idx, s32 param_2, s32 param_3) {
    u8* s = lbl_802C6A80 + (idx << 8);
    s32 r;
    if (*(u32*)(s + 0x1c) != 0) {
        return 2;
    }
    s[0] = 0x14;
    *(s32*)(s + 0x18) = param_2;
    *(s32*)(s + 0x14) = param_3;
    *(void**)(s + 0x1c) = (void*)fn_801404EC;
    r = fn_801406B0(idx, 1, 5, fn_80140128);
    if (r == 0) {
        r = fn_80140520(idx);
    }
    return r;
}

extern "C" void fn_80140288(s32 idx) {
    u8* s = lbl_802C6A80 + (idx << 8);
    if (*(s32*)(s + 0x20) != 0) {
        return;
    }
    **(u8**)(s + 0x14) = s[5] & 0x3a;
}

extern "C" s32 fn_801402B8(s32 idx, void* param_2, s32 param_3, s32 param_4) {
    u8* s = lbl_802C6A80 + (idx << 8);
    if (*(u32*)(s + 0x1c) != 0) {
        return 2;
    }
    s[0] = 0x15;
    memcpy(s + 1, param_2, 4);
    *(void**)(s + 0x18) = param_2;
    *(s32*)(s + 0x14) = param_3;
    *(s32*)(s + 0x1c) = param_4;
    return fn_801406B0(idx, 5, 1, fn_80140288);
}

extern "C" s32 fn_8014034C(s32 idx, void* param_2, s32 param_3) {
    u8* s = lbl_802C6A80 + (idx << 8);
    s32 r;
    if (*(u32*)(s + 0x1c) != 0) {
        r = 2;
    } else {
        s[0] = 0x15;
        memcpy(s + 1, param_2, 4);
        *(void**)(s + 0x18) = param_2;
        *(s32*)(s + 0x14) = param_3;
        *(void**)(s + 0x1c) = (void*)fn_801404EC;
        r = fn_801406B0(idx, 5, 1, fn_80140288);
    }
    return r != 0 ? r : fn_80140520(idx);
}

extern "C" void fn_80140410(int idx, int param_2, OSContext* param_3) {
    u8* b = lbl_802C6A80 + (idx << 8);
    OSContext ctx;
    void (*cb)(int);
    void (*cb2)(int, int);
    if (lbl_802FF388 == 0) {
        if ((param_2 & 0xf) != 0) {
            *(s32*)(b + 0x20) = 1;
        } else {
            *(s32*)(b + 0x20) = 0;
        }
        cb = *(void (**)(int))(b + 0x38);
        if (cb != 0) {
            *(s32*)(b + 0x38) = 0;
            cb(idx);
        }
        cb2 = *(void (**)(int, int))(b + 0x1c);
        if (cb2 != 0) {
            OSClearContext(&ctx);
            OSSetCurrentContext(&ctx);
            cb2 = *(void (**)(int, int))(b + 0x1c);
            *(s32*)(b + 0x1c) = 0;
            cb2(idx, *(s32*)(b + 0x20));
            OSClearContext(&ctx);
            OSSetCurrentContext(param_3);
        }
    }
}

extern "C" int SITransfer(int, void*, u32, void*, u32, void (*)(int, int, OSContext*), s64);
extern "C" void __OSReschedule(void);
extern "C" void fn_8014058C(int idx, u32 type) {
    u8* b = lbl_802C6A80 + (idx * 0x100);
    OSContext ctx;
    OSContext* old;
    void (*cb)(int);
    void (*cb2)(int, int);
    if (lbl_802FF388 == 0) {
        if ((type & 0xff) || (type & 0xffff0000) != 0x40000) {
            *(s32*)(b + 0x20) = 1;
        } else {
            if (SITransfer(idx, b, *(u32*)(b + 0xc), b + 5, *(u32*)(b + 0x10), fn_80140410, *(s64*)(b + 0x30))) return;
            *(s32*)(b + 0x20) = 2;
        }
        cb = *(void (**)(int))(b + 0x38);
        if (cb != 0) {
            *(s32*)(b + 0x38) = 0;
            cb(idx);
        }
        if (*(void (**)(int, int))(b + 0x1c)) {
            old = OSGetCurrentContext();
            OSClearContext(&ctx);
            OSSetCurrentContext(&ctx);
            cb2 = *(void (**)(int, int))(b + 0x1c);
            *(s32*)(b + 0x1c) = 0;
            cb2(idx, *(s32*)(b + 0x20));
            OSClearContext(&ctx);
            OSSetCurrentContext(old);
            __OSReschedule();
        }
    }
}

extern "C" s64 fn_80140724(s32 idx, s64 value)
{
    s32* p = (s32*)((u8*)lbl_802C6A80 + idx * 0x100);
    s64 prev;

    prev = *(s64*)&p[12];
    p[13] = (s32)value;
    p[12] = (s32)(value >> 32);
    return prev;
}

extern "C" void fn_80140748(u8* param_1) {
    s32 idx;
    u8* b;
    if (lbl_802C6A80 + 0xa8 == param_1) {
        idx = 0;
    } else if (lbl_802C6A80 + 0x1a8 == param_1) {
        idx = 1;
    } else if (lbl_802C6A80 + 0x2a8 == param_1) {
        idx = 2;
    } else if (lbl_802C6A80 + 0x3a8 == param_1) {
        idx = 3;
    } else {
        fn_80007AB8(lbl_80293C28, 0xa9, lbl_80293C34);
        idx = -1;
    }
    b = lbl_802C6A80 + (idx << 8);
    DSPSendMailToDSP(0xabba0000);
    while (DSPCheckMailToDSP() != 0) {}
    DSPSendMailToDSP(*(u32*)(b + 0xf8));
    while (DSPCheckMailToDSP() != 0) {}
}

extern "C" void fn_80140824(u8* p)
{
    s32 idx;
    u8* base = (u8*)lbl_802C6A80;

    if (base + 0xa8 == p) {
        idx = 0;
    } else {
        base += 0x100;
        if (base + 0xa8 == p) {
            idx = 1;
        } else if (base + 0x1a8 == p) {
            idx = 2;
        } else {
            base += 0x100;
            if (base + 0x1a8 == p) {
                idx = 3;
            } else {
                fn_80007AB8(lbl_80293C28, 0xa9, lbl_80293C34);
                idx = -1;
            }
        }
    }
    fn_8013F620(idx, 0);
}

extern "C" void fn_801409B0(u8* p) {
    NaviNode* tail;
    NaviNode* next;
    tail = *(NaviNode**)(p + 0xe64);
    if (tail != 0) {
        while ((next = tail->next) != 0) {
            tail = next;
        }
        if (lbl_802FF394 != 0) {
            tail->next = lbl_802FF394;
            lbl_802FF394->prev = tail;
        }
        lbl_802FF394 = *(NaviNode**)(p + 0xe64);
        *(NaviNode**)(p + 0xe64) = 0;
    }
    tail = *(NaviNode**)(p + 0xe68);
    if (tail != 0) {
        while ((next = tail->next) != 0) {
            tail = next;
        }
        if (lbl_802FF394 != 0) {
            tail->next = lbl_802FF394;
            lbl_802FF394->prev = tail;
        }
        lbl_802FF394 = *(NaviNode**)(p + 0xe68);
        *(NaviNode**)(p + 0xe68) = 0;
    }
    tail = *(NaviNode**)(p + 0xe6c);
    if (tail != 0) {
        while ((next = tail->next) != 0) {
            tail = next;
        }
        if (lbl_802FF394 != 0) {
            tail->next = lbl_802FF394;
            lbl_802FF394->prev = tail;
        }
        lbl_802FF394 = *(NaviNode**)(p + 0xe6c);
        *(NaviNode**)(p + 0xe6c) = 0;
    }
}

extern "C" NaviNode* fn_80140A8C(s32 key, u8 type) {
    NaviNode* node;
    NaviNode* cur;
    NaviNode* prev;
    NaviNode* next;
    node = lbl_802FF394;
    if (node != 0) {
        next = node->next;
        lbl_802FF394 = next;
        if (next != 0) {
            lbl_802FF394->prev = 0;
        }
        node->key = key;
        node->type = type;
        node->slot = (lbl_802FF390 + type * 0x38)[0x1518];
        cur = ((NaviNode**)(lbl_802FF390 + node->slot * 4))[0x399];
        prev = 0;
        while (cur != 0) {
            if (cur->key > node->key) {
                node->next = cur;
                node->prev = prev;
                if (prev != 0) {
                    prev->next = node;
                } else {
                    ((NaviNode**)(lbl_802FF390 + node->slot * 4))[0x399] = node;
                }
                cur->prev = node;
                return node;
            }
            prev = cur;
            cur = cur->next;
        }
        node->prev = prev;
        if (prev != 0) {
            prev->next = node;
        } else {
            ((NaviNode**)(lbl_802FF390 + node->slot * 4))[0x399] = node;
        }
        node->next = 0;
        return node;
    }
    return 0;
}

