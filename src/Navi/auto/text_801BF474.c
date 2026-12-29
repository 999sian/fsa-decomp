#include "dolphin/types.h"
extern "C" {
#include "dolphin/exi.h"
}
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801bf474-0x801c0018 (19 functions). split_file divides it into the game's real files.

extern u8 Scb_802F6CC0[];
extern "C" BOOL fn_801BF7E0(BOOL commit, u32 offset);
extern "C" BOOL OSDisableInterrupts(void);
extern "C" BOOL OSRestoreInterrupts(BOOL level);
extern "C" u64 OSGetTime(void);
extern "C" u32 fn_801BF4D4(u8* param_1, u32 param_2, u32 param_3);
extern "C" void fn_801BF474(void) {
    u8* puVar3 = Scb_802F6CC0;
    u32* puVar4 = (u32*)(puVar3 + 0x40);
    u32 uVar1 = *puVar4;
    *(u32*)(puVar3 + 0x4c) = fn_801BF4D4(puVar3 + uVar1, uVar1, 0x40 - uVar1);
    if (*(volatile s32*)(puVar3 + 0x4c) != 0) {
        *puVar4 = 0x40;
    }
}

extern "C" u32 fn_801BF4D4(u8* buffer, u32 offset, u32 size) {
    BOOL err;
    u32 cmd;
    if (!EXILock(0, 1, (EXICallback)fn_801BF474)) return FALSE;
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return FALSE;
    }
    cmd = 0xA0000000 | ((offset << 6) + 0x100);
    err = EXIImm(0, &cmd, 4, 1, 0) ? FALSE : TRUE;
    err |= EXISync(0) ? FALSE : TRUE;
    err |= EXIImmEx(0, buffer, size, 1) ? FALSE : TRUE;
    err |= EXIDeselect(0) ? FALSE : TRUE;
    EXIUnlock(0);
    return err ? FALSE : TRUE;
}

extern "C" void DCInvalidateRange(void*, u32);
extern "C" u16 OSGetGbsMode(void);
extern "C" void OSSetGbsMode(u16);
#pragma scheduling off
extern "C" void __OSInitSram(void) {
    BOOL sync = FALSE;
    u8* scb = Scb_802F6CC0;
    *(BOOL*)(scb + 0x44) = sync;
    *(BOOL*)(scb + 0x48) = sync;
    DCInvalidateRange(scb, 64);
    if (!EXILock(0, 1, 0)) {
        sync = FALSE;
    } else if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
    } else {
        u32 cmd = 0x20000100;
        BOOL err = EXIImm(0, &cmd, 4, 1, 0) ? FALSE : TRUE;
        err |= EXISync(0) ? FALSE : TRUE;
        err |= EXIDma(0, scb, 64, 0, 0) ? FALSE : TRUE;
        err |= EXISync(0) ? FALSE : TRUE;
        err |= EXIDeselect(0) ? FALSE : TRUE;
        EXIUnlock(0);
        sync = err ? FALSE : TRUE;
    }
    *(BOOL*)(scb + 0x4c) = sync;
    *(u32*)(scb + 0x40) = 64;
    OSSetGbsMode(OSGetGbsMode());
}
#pragma scheduling reset
extern "C" u8* __OSLockSram(void) {
    u8* puVar3 = Scb_802F6CC0;
    BOOL uVar2 = OSDisableInterrupts();
    s32* flag = (s32*)(puVar3 + 0x48);
    if (*flag != 0) {
        OSRestoreInterrupts(uVar2);
        puVar3 = 0;
    } else {
        *(BOOL*)(puVar3 + 0x44) = uVar2;
        *flag = 1;
    }
    return puVar3;
}

extern "C" u8* __OSLockSramEx(void) {
    u8* puVar3 = Scb_802F6CC0;
    s32* flag = (s32*)(puVar3 + 0x48);
    BOOL uVar2 = OSDisableInterrupts();
    if (*flag != 0) {
        OSRestoreInterrupts(uVar2);
        return 0;
    } else {
        *(BOOL*)(puVar3 + 0x44) = uVar2;
        *flag = 1;
    }
    return puVar3 + 0x14;
}

#pragma opt_lifetimes off
extern "C" BOOL fn_801BF7E0(BOOL commit, u32 offset) {
    u8* scb = Scb_802F6CC0;
    if (commit) {
        if (offset == 0) {
            if ((scb[0x13] & 3) > 2U) scb[0x13] = scb[0x13] & ~3U;
            volatile u16* sums = (u16*)scb;
            sums[0] = sums[1] = 0;
            for (u16* p = (u16*)(scb + 12); p < (u16*)(scb + 20); ++p) {
                sums[0] += *p;
                sums[1] += ~*p;
            }
        }
        volatile u32* dirty = (u32*)(scb + 0x40);
        if (offset < *dirty) *dirty = offset;
        if (*dirty <= 0x14) {
            u8* ex = scb + 0x14;
            u16 mode = *(u16*)(ex + 0x28);
            if ((mode & 0x7c00) == 0x5000 || (mode & 0xc0) == 0xc0)
                *(u16*)(ex + 0x28) = 0;
        }
        u32 pos = *dirty;
        *(u32*)(scb + 0x4c) = fn_801BF4D4(scb + pos, pos, 0x40 - pos);
        if (*(volatile s32*)(scb + 0x4c)) *dirty = 0x40;
    }
    *(BOOL*)(scb + 0x48) = FALSE;
    OSRestoreInterrupts(*(BOOL*)(scb + 0x44));
    return *(BOOL*)(scb + 0x4c);
}
#pragma opt_lifetimes reset
extern "C" BOOL __OSUnlockSram(BOOL commit) {
    return fn_801BF7E0(commit, 0U);
}

extern "C" void __OSUnlockSramEx(u32 param_1) {
    fn_801BF7E0(param_1, 0x14);
}

extern "C" u32 __OSSyncSram(void) {
    return *(u32*)(Scb_802F6CC0 + 0x4c);
}

extern "C" BOOL fn_801BFB74(void) {
    u8* puVar3 = Scb_802F6CC0;
    BOOL uVar2 = OSDisableInterrupts();
    if (*(u32*)(puVar3 + 0x48) != 0) {
        OSRestoreInterrupts(uVar2);
        puVar3 = 0;
    } else {
        *(u32*)(puVar3 + 0x48) = 1;
        *(BOOL*)(puVar3 + 0x44) = uVar2;
    }
    BOOL bVar1 = (puVar3[0x13] & 4) ? 1 : 0;
    fn_801BF7E0(0, 0);
    return bVar1;
}

extern "C" u8 fn_801BFBF4(void) {
    u8* puVar3 = Scb_802F6CC0;
    BOOL uVar2 = OSDisableInterrupts();
    s32* flag = (s32*)(puVar3 + 0x48);
    if (*flag != 0) {
        OSRestoreInterrupts(uVar2);
        puVar3 = 0;
    } else {
        *(BOOL*)(puVar3 + 0x44) = uVar2;
        *flag = 1;
    }
    u8 bVar1 = (puVar3[0x13] >> 7) & 1;
    fn_801BF7E0(0, 0);
    return bVar1;
}

extern "C" u16 OSGetWirelessID(s32 channel) {
    const u16* ids = (const u16*)(__OSLockSramEx() + 0x1c);
    u16 id = ids[channel];
    __OSUnlockSramEx(0);
    return id;
}

extern "C" void OSSetWirelessID(s32 channel, u16 id) {
    u16* ids = (u16*)(__OSLockSramEx() + 0x1c);
    if (ids[channel] != id) {
        ids[channel] = id;
        __OSUnlockSramEx(1);
    } else {
        __OSUnlockSramEx(0);
    }
}

extern "C" u16 fn_801BFC64(u32 param_1) {
    u8* puVar3 = Scb_802F6CC0;
    s32* flag = (s32*)(puVar3 + 0x48);
    BOOL uVar2 = OSDisableInterrupts();
    u8* p;
    if (*flag != 0) {
        OSRestoreInterrupts(uVar2);
        p = 0;
    } else {
        *(BOOL*)(puVar3 + 0x44) = uVar2;
        *flag = 1;
        p = puVar3 + 0x14;
    }
    u16 uVar1 = *(u16*)(p + param_1 * 2 + 0x1c);
    fn_801BF7E0(0, 0x14);
    return uVar1;
}

extern "C" void fn_801BFCE8(u32 param_1, u16 param_2) {
    u8* puVar3 = Scb_802F6CC0;
    s32* flag = (s32*)(puVar3 + 0x48);
    BOOL uVar2 = OSDisableInterrupts();
    u8* p;
    if (*flag != 0) {
        OSRestoreInterrupts(uVar2);
        p = 0;
    } else {
        *(BOOL*)(puVar3 + 0x44) = uVar2;
        *flag = 1;
        p = puVar3 + 0x14;
    }
    u16* pVar = (u16*)(p + param_1 * 2 + 0x1c);
    if (*pVar == param_2) {
        fn_801BF7E0(0, 0x14);
    } else {
        *pVar = param_2;
        fn_801BF7E0(1, 0x14);
    }
}

extern "C" void OSSetGbsMode(u16 param_1) {
    u16* p;
    BOOL level;

    if (((param_1 & 0x7c00) == 0x5000) || ((param_1 & 0xc0) == 0xc0)) {
        param_1 = 0;
    }
    level = OSDisableInterrupts();
    if (*(u32*)(Scb_802F6CC0 + 0x48) == 0) {
        *(u32*)(Scb_802F6CC0 + 0x48) = 1;
        *(BOOL*)(Scb_802F6CC0 + 0x44) = level;
        p = (u16*)(Scb_802F6CC0 + 0x14);
    } else {
        OSRestoreInterrupts(level);
        p = 0;
    }
    if (param_1 == *(u16*)((u8*)p + 0x28)) {
        fn_801BF7E0(0, 0x14);
    } else {
        *(u16*)((u8*)p + 0x28) = param_1;
        fn_801BF7E0(1, 0x14);
    }
}

extern "C" void fn_801BFEBC(s32* param_1, s32 param_2) {
    param_1[0] = param_2;
    param_1[3] = 0;
    param_1[2] = 0;
    param_1[1] = 0;
    param_1[5] = -1;
    param_1[4] = 0;
    param_1[7] = 0;
    param_1[6] = 0;
}

extern "C" void fn_801BFEE8(void* param_1) {
    u8* p = (u8*)param_1;
    *(s32*)(p + 0x28) = 1;
    u64 t = OSGetTime();
    *(u32*)(p + 0x24) = (u32)t;
    *(u32*)(p + 0x20) = (u32)(t >> 32);
}

extern "C" void fn_801BFF24(u8* p1) {
    u64 now;
    s64 delta;

    if (*(s32*)(p1 + 0x28) != 0) {
        now = OSGetTime();
        delta = now - *(s64*)(p1 + 0x20);
        *(s64*)(p1 + 0x8) += delta;
        *(s32*)(p1 + 0x28) = 0;
        *(s32*)(p1 + 0x4) += 1;
        if (*(s64*)(p1 + 0x18) < delta) {
            *(s64*)(p1 + 0x18) = delta;
        }
        if (delta < *(s64*)(p1 + 0x10)) {
            *(s64*)(p1 + 0x10) = delta;
        }
    }
}

extern "C" void fn_801BFFF0(u32* param_1) {
    param_1[3] = 0;
    param_1[2] = 0;
    param_1[1] = 0;
    param_1[5] = 0xffffffff;
    param_1[4] = 0;
    param_1[7] = 0;
    param_1[6] = 0;
}

