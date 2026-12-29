#include "types.h"
#include "dolphin/card.h"
#include "Navi/m_Do_MemCard.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80015d50-0x80016924 (21 functions). split_file divides it into the game's real files.

extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" void fn_8015AB1C(void*);
extern "C" BOOL fn_801BE5B4(void*);
extern "C" void fn_801BE47C(void*);
extern "C" void fn_801BE764(void*);
extern "C" void mDoMemCd_setCardState(void*, s32 result);
extern "C" s32 fn_801D703C(u8, void*, void*);
extern "C" void fn_801D7158(void*);
extern u8 g_mDoMemCd_fileName[];
extern "C" void fn_801D2BDC(void);
extern "C" void fn_801BE368(void*);
extern "C" void fn_801BE670(void*);
extern "C" u32 fn_801C027C(void);
extern "C" s32 fn_801C1594(void);
extern "C" void fn_801C0884(void*, void*, s32, void*, u32, s32, s32);
extern "C" void fn_801C0EEC(void*);
extern "C" u32 fn_800168D0(void);
extern "C" void fn_8015D1F4(void* p, u32 a, s32 b);
extern "C" void fn_8015D29C(void* p, s32 a);
extern "C" void fn_80159BA4(s32 a);
extern u8 g_mDoMemCd_control[];
extern u8 lbl_802A4560[];
extern u8 lbl_802A3560[];
extern "C" void fn_801BE3A0(void*);
extern "C" void fn_801BE690(void*, void*);
extern "C" void mDoMemCd_restore(void*);
extern "C" s32 fn_801D59DC(s32 chan);
extern u8 sCardWorkArea[];
extern "C" void mDoMemCd_store(void*);
extern "C" void fn_80016540(void*);
extern "C" void fn_80016618(void*);
extern "C" void fn_80016484(void*);
extern "C" s32 fn_801D6CC4(u8);
extern "C" void* fn_80015D50(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80015D8C(void* param_1) {
    u8* p = (u8*)param_1;
    fn_801D2BDC();
    p[0x1fa5] = 0;
    p[0x1fa6] = 2;
    *(s32*)(p + 0x1fac) = 0;
    *(s32*)(p + 0x1fa8) = 0;
    p[0x1fa4] = 0;
    fn_801BE368(p + 0x1fb0);
    fn_801BE670(p + 0x1fc8);
    fn_801C027C();
    s32 iVar1 = fn_801C1594();
    fn_801C0884(lbl_802A4560, (void*)fn_800168D0, 0, lbl_802A3560 + 0x1000, 0x1000, iVar1 + 1, 1);
    fn_801C0EEC(lbl_802A4560);
}

extern s32 g_mDoRst_reset;
extern "C" BOOL fn_801D5AFC(s32 channel);
extern "C" u32 mDoMemCd_getStatus(void*, s32 channel);

extern "C" void fn_80015E2C(void* param_1) {
    u8* p = (u8*)param_1;
    do {
        fn_801BE3A0(p + 0x1fb0);
        while (*(s32*)(p + 0x1fa8) == 0) {
            fn_801BE690(p + 0x1fc8, p + 0x1fb0);
        }
        switch (*(s32*)(p + 0x1fa8)) {
        case 1:
            mDoMemCd_restore(p);
            break;
        case 2:
            mDoMemCd_store(p);
            break;
        case 3:
            fn_80016484(p);
            break;
        case 4:
            fn_80016540(p);
            break;
        case 5:
            fn_80016618(p);
            break;
        }
        *(s32*)(p + 0x1fa8) = 0;
        fn_801BE47C(p + 0x1fb0);
    } while (1);
}

// Watches the card slot: asks the memory card thread to mount a card that was put in, or to unmount one
// that was taken out. A console reset unmounts the card too.
extern "C" void mDoMemCd_update(void* param_1) {
    mDoMemCd_Ctrl_c* card = (mDoMemCd_Ctrl_c*)param_1;
    if (g_mDoRst_reset) {
        OSLockMutex(&card->mutex);
        card->command = NAVI_MEMCARD_COMMAND_DETACH;
        card->probeStat = NAVI_MEMCARD_PROBE_RESET;
        OSUnlockMutex(&card->mutex);
        OSSignalCond(&card->cond);
    } else if (mDoMemCd_getStatus(card, 0) != NAVI_MEMCARD_STATUS_BUSY) {
        if (CARDProbe(0) && mDoMemCd_getStatus(card, 0) == NAVI_MEMCARD_STATUS_NO_CARD) {
            OSLockMutex(&card->mutex);
            card->probeStat = NAVI_MEMCARD_PROBE_INSERTED;
            card->command = NAVI_MEMCARD_COMMAND_ATTACH;
            OSUnlockMutex(&card->mutex);
            OSSignalCond(&card->cond);
        } else if (!CARDProbe(0) && mDoMemCd_getStatus(card, 0) != NAVI_MEMCARD_STATUS_NO_CARD) {
            OSLockMutex(&card->mutex);
            card->probeStat = NAVI_MEMCARD_PROBE_REMOVED;
            card->command = NAVI_MEMCARD_COMMAND_DETACH;
            OSUnlockMutex(&card->mutex);
            OSSignalCond(&card->cond);
        }
    }
}

extern "C" s32 mDoMemCdRWm_Restore(void*, void*, s32);
void mDoMemCd_restore(void* param_1) {
    u8 auStack_28[0x20];
    s32 iVar1 = fn_801D703C(((u8*)param_1)[0x1fa4], g_mDoMemCd_fileName, auStack_28);

    if (iVar1 == 0) {
        iVar1 = mDoMemCdRWm_Restore(auStack_28, param_1, 0x1fa4);
        if (iVar1 == 0) {
            *(s32*)((u8*)param_1 + 0x1fac) = 3;
        } else {
            mDoMemCd_setCardState(param_1, iVar1);
        }
        fn_801D7158(auStack_28);
    } else {
        mDoMemCd_setCardState(param_1, iVar1);
    }
}

extern "C" s32 fn_801D74FC(u8, void*, u32, void*);
extern "C" s32 mDoMemCdRWm_Store(void*, void*, s32);
// Writes the save file from the manager's data, on the memory card thread. Creates the file first if the card has
// none. When the card is in any other state, `result` is used without ever being set, as in the original.
extern "C" void mDoMemCd_store(void* param_1) {
    s32 result;
    CARDFileInfo file;
    mDoMemCd_Ctrl_c* card = (mDoMemCd_Ctrl_c*)param_1;
    if (card->state == NAVI_MEMCARD_STATE_NO_FILE) {
        result = CARDCreate(card->cardSlot, (const char*)g_mDoMemCd_fileName, NAVI_MEMCARD_FILE_SIZE, &file);
        if (result == CARD_RESULT_READY) {
            card->state = NAVI_MEMCARD_STATE_READY;
        } else if (result == CARD_RESULT_EXIST) {
            card->state = NAVI_MEMCARD_STATE_READY;
        } else {
            mDoMemCd_setCardState(card, result);
        }
    }
    if (card->state == NAVI_MEMCARD_STATE_READY) {
        result = CARDOpen(card->cardSlot, (const char*)g_mDoMemCd_fileName, &file);
        if (result == CARD_RESULT_READY) {
            result = mDoMemCdRWm_Store(&file, card, NAVI_MEMCARD_DATA_SIZE);
            if (result != CARD_RESULT_READY) {
                mDoMemCd_setCardState(card, result);
            } else {
                card->state = NAVI_MEMCARD_STATE_STORED;
            }
            CARDClose(&file);
        } else {
            mDoMemCd_setCardState(card, result);
        }
    } else {
        mDoMemCd_setCardState(card, result);
    }
}

extern "C" void fn_80016170(void* param_1) {
    u8* p = (u8*)param_1;
    if (fn_801BE5B4(p + 0x1fb0)) {
        *(s32*)(p + 0x1fa8) = 3;
        fn_801BE47C(p + 0x1fb0);
        fn_801BE764(p + 0x1fc8);
    }
}

extern "C" void fn_800161C0(void* param_1, void* param_2, u32 param_3, s32 param_4) {
    u8* p = (u8*)param_1;
    if (fn_801BE5B4(p + 0x1fb0)) {
        memcpy(p + param_4, param_2, param_3);
        *(s32*)(p + 0x1fa8) = 2;
        fn_801BE47C(p + 0x1fb0);
        fn_801BE764(p + 0x1fc8);
    }
}

extern "C" void fn_80016244(void* param_1) {
    u8* p = (u8*)param_1;
    if (fn_801BE5B4(p + 0x1fb0)) {
        *(s32*)(p + 0x1fa8) = 1;
        fn_801BE47C(p + 0x1fb0);
        fn_801BE764(p + 0x1fc8);
    }
}

#pragma use_lmw_stmw off
extern "C" u32 fn_80016294(void* param_1, void* param_2, u32 param_3, s32 param_4) {
    u8* p = (u8*)param_1;
    u32 result = 0;
    if (fn_801BE5B4(p + 0x1fb0)) {
        if (*(s32*)(p + 0x1fac) == 3) {
            memcpy(param_2, p + param_4, param_3);
            result = 1;
            *(s32*)(p + 0x1fac) = 1;
        } else {
            result = 2;
        }
        fn_801BE47C(p + 0x1fb0);
    }
    return result;
}

#pragma use_lmw_stmw reset
extern "C" s32 fn_80016320(void* param_1) {
    u8* p = (u8*)param_1;
    s32 result = 0;
    if (fn_801BE5B4(p + 0x1fb0)) {
        if (*(s32*)(p + 0x1fac) == 4) {
            *(s32*)(p + 0x1fac) = 1;
            result = 1;
        } else if (*(s32*)(p + 0x1fac) == 1) {
            result = 0;
        } else {
            result = 2;
        }
        fn_801BE47C(p + 0x1fb0);
    }
    return result;
}

// Returns the card's state as a NaviMemCardStatus, or BUSY while the memory card thread holds the mutex.
// The channel is ignored.
extern "C" u32 mDoMemCd_getStatus(void* param_1, s32 channel) {
    mDoMemCd_Ctrl_c* card = (mDoMemCd_Ctrl_c*)param_1;
    s32 status;
    if (OSTryLockMutex(&card->mutex)) {
        switch (card->state) {
        case NAVI_MEMCARD_STATE_READY:
            status = NAVI_MEMCARD_STATUS_READY;
            break;
        case NAVI_MEMCARD_STATE_NO_FILE:
            status = NAVI_MEMCARD_STATUS_NO_FILE;
            break;
        case NAVI_MEMCARD_STATE_RESTORED:
            status = NAVI_MEMCARD_STATUS_RESTORED;
            break;
        case NAVI_MEMCARD_STATE_STORED:
            status = NAVI_MEMCARD_STATUS_STORED;
            break;
        case NAVI_MEMCARD_STATE_FORMATTED:
            status = NAVI_MEMCARD_STATUS_FORMATTED;
            break;
        case NAVI_MEMCARD_STATE_NO_CARD:
            status = NAVI_MEMCARD_STATUS_NO_CARD;
            break;
        case NAVI_MEMCARD_STATE_WRONG_ENCODING:
            status = NAVI_MEMCARD_STATUS_WRONG_ENCODING;
            break;
        case NAVI_MEMCARD_STATE_BROKEN:
            status = NAVI_MEMCARD_STATUS_BROKEN;
            break;
        case NAVI_MEMCARD_STATE_NO_SPACE:
            status = NAVI_MEMCARD_STATUS_NO_SPACE;
            break;
        case NAVI_MEMCARD_STATE_NO_ENTRY:
            status = NAVI_MEMCARD_STATUS_NO_ENTRY;
            break;
        case NAVI_MEMCARD_STATE_WRONG_DEVICE:
            status = NAVI_MEMCARD_STATUS_WRONG_DEVICE;
            break;
        case NAVI_MEMCARD_STATE_WRONG_SECTOR_SIZE:
            status = NAVI_MEMCARD_STATUS_WRONG_SECTOR_SIZE;
            break;
        case NAVI_MEMCARD_STATE_IO_ERROR:
            status = NAVI_MEMCARD_STATUS_IO_ERROR;
            break;
        case NAVI_MEMCARD_STATE_UNK_13:
            status = NAVI_MEMCARD_STATUS_BUSY;
            break;
        }
        OSUnlockMutex(&card->mutex);
        return status;
    }
    return NAVI_MEMCARD_STATUS_BUSY;
}

extern "C" void fn_80016484(void* param_1) {
    u8* p = (u8*)param_1;
    u32 uVar1 = fn_801D6CC4(p[0x1fa4]);
    if (uVar1 == 0) {
        *(s32*)(p + 0x1fac) = 5;
    } else {
        mDoMemCd_setCardState(p, uVar1);
    }
}

extern "C" void fn_801BE47C(void*);
extern "C" BOOL fn_801BE5B4(void*);
extern "C" s32 fn_800164D0(void* param_1) {
    u8* p = (u8*)param_1;
    s32 result = 0;
    if (fn_801BE5B4(p + 0x1fb0)) {
        if (*(s32*)(p + 0x1fac) == 5) {
            *(s32*)(p + 0x1fac) = 2;
            result = 1;
        } else {
            result = 2;
        }
        fn_801BE47C(p + 0x1fb0);
    }
    return result;
}

extern "C" s32 fn_801D5B34(u8, void*, s32*);
extern "C" BOOL mDoMemCd_mount(void*);
extern "C" BOOL fn_80016730(void*);
extern "C" s32 fn_80016790(void*);
extern "C" void fn_80016540(void* param_1) {
    u8* p = (u8*)param_1;
    u8 buf[4];
    s32 type;
    if (fn_801D5B34(p[0x1fa4], buf, &type) == -2) {
        *(s32*)(p + 0x1fac) = 10;
    } else if (type != 0x2000) {
        *(s32*)(p + 0x1fac) = 11;
    } else if (mDoMemCd_mount(p)) {
        if (fn_80016730(p)) {
            *(s32*)(p + 0x1fac) = 1;
        } else {
            switch (fn_80016790(p)) {
            case 3:
                break;
            case 0:
                *(s32*)(p + 0x1fac) = 2;
                break;
            case 1:
                *(s32*)(p + 0x1fac) = 8;
                break;
            case 2:
                *(s32*)(p + 0x1fac) = 9;
                break;
            }
        }
    }
}

extern "C" void fn_801D647C(u8);
extern "C" void fn_80016618(void* param_1) {
    u8* p = (u8*)param_1;
    fn_801D647C(p[0x1fa4]);
    *(s32*)(p + 0x1fac) = 0;
}

// Adapted from zeldaret/tww m_Do_MemCard.cpp (CC0); NT uses a smaller file.
struct NaviCard {
    u8 data[0x1fa4];
    u8 slot;
    u8 copyPosition;
    u8 probeStatus;
    s32 command;
    s32 state;
};

// Mounts the card in the slot and checks its file system, on the memory card thread. Returns TRUE if the card can
// be used; otherwise sets the state to say why not (an error not listed here leaves the state as it was).
extern "C" BOOL mDoMemCd_mount(void* param_1) {
    mDoMemCd_Ctrl_c* card = (mDoMemCd_Ctrl_c*)param_1;
    switch (CARDMount(card->cardSlot, sCardWorkArea, NULL)) {
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_FATAL_ERROR:
        card->state = NAVI_MEMCARD_STATE_IO_ERROR;
        return FALSE;
    case CARD_RESULT_NOCARD:
        card->state = NAVI_MEMCARD_STATE_NO_CARD;
        return FALSE;
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_READY:
        if (CARDCheck(card->cardSlot) == CARD_RESULT_READY)
            return TRUE;
        card->state = NAVI_MEMCARD_STATE_BROKEN;
        return FALSE;
    case CARD_RESULT_ENCODING:
        card->state = NAVI_MEMCARD_STATE_WRONG_ENCODING;
        return FALSE;
    default:
        return FALSE;
    }
}

extern "C" BOOL fn_80016730(void* param_1) {
    u8 auStack_28[0x20];
    s32 iVar1 = fn_801D703C(((u8*)param_1)[0x1fa4], g_mDoMemCd_fileName, auStack_28);
    if (iVar1 == 0) {
        fn_801D7158(auStack_28);
        return TRUE;
    } else {
        mDoMemCd_setCardState(param_1, iVar1);
        return FALSE;
    }
}

extern "C" s32 fn_801D2DE4(s32 slot, s32* bytes, s32* entries);
extern "C" s32 fn_80016790(void* controller) {
    s32 bytes, entries;
    s32 error = fn_801D2DE4(((NaviCard*)controller)->slot, &bytes, &entries);
    if (error != CARD_RESULT_READY) {
        mDoMemCd_setCardState(controller, error);
        return 3;
    }
    if (bytes < 0x6000)
        return 1;
    return entries < 1 ? 2 : 0;
}

extern "C" void mDoMemCd_setCardState(void* controller, s32 error) {
    NaviCard* card = (NaviCard*)controller;
    switch (error) {
    case CARD_RESULT_IOERROR:
    case CARD_RESULT_FATAL_ERROR:
        card->state = 12;
        break;
    case CARD_RESULT_NOCARD:
        card->state = 0;
        break;
    case CARD_RESULT_BROKEN:
    case CARD_RESULT_READY:
        if (fn_801D59DC(card->slot) != CARD_RESULT_READY)
            card->state = 7;
        break;
    case CARD_RESULT_ENCODING:
        card->state = 6;
        break;
    case CARD_RESULT_NOFILE:
        card->state = 2;
        break;
    }
}

#pragma dont_inline on
extern "C" u32 fn_800168D0(void) {
    u8 auStack_80[0x80];
    fn_8015D1F4(auStack_80, fn_801C027C(), 0);
    fn_8015D29C(auStack_80, -1);
    fn_80159BA4(0);
    fn_80015E2C(g_mDoMemCd_control);
    return 0;
}
#pragma dont_inline reset
