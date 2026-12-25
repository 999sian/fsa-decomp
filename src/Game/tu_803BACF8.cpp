#include "dolphin/card.h"
#include "dolphin/os.h"
#include <string.h>


static u8 saveBlock0[0x2000] ATTRIBUTE_ALIGN(32);
static u8 saveBlock1[0x2000] ATTRIBUTE_ALIGN(32);
static u8 saveBanner[0x2000] ATTRIBUTE_ALIGN(32);
static u8 saveData0[0x1d4c] ATTRIBUTE_ALIGN(32);
static u8 saveData1[0x1d4c] ATTRIBUTE_ALIGN(32);

extern "C" u8 lbl_8051E2C0[];
extern "C" u8 lbl_80529DEC[];
extern "C" u8 lbl_8051C1A0[];
extern "C" char lbl_80476578[];
extern "C" void* GetSharedArchiveResource(u32 tag, char* name);
extern "C" int snprintf(char* s, unsigned long n, const char* fmt, ...);

static inline u32 calcCardChecksum(const void* data) {
    u16 inv = 0;
    u32 sum = 0;
    const u16* p = (const u16*)data;
    for (s32 i = 0xffe; i > 0; i--) {
        u16 value = *p++;
        sum += value;
        inv += ~value;
    }
    return (sum << 16) | inv;
}
#pragma optimization_level 3
extern "C" void fn_803BACF8(u8* param_1, u8 param_2) {
param_1 += param_2 * 200;
u32 inv = 0;
u32 sum = 0;
u8* p = param_1;
for (s32 i=192; i>0; i--) {
u8 b = *p++;
sum += b;
inv += ~b;
}
*(u32*)(param_1+0xc4) = inv;
*(u32*)(param_1+0xc0) = sum;
}
#pragma optimization_level 3
extern "C" bool SaveSlot_IsChecksumValid(u8* param_1) {
u32 inv = 0;
u32 sum = 0;
u8* p = param_1;
for (s32 i=192; i>0; i--) {
u8 b = *p++;
sum += b;
inv += ~b;
}
u64 checksum = ((u64)sum << 32) | inv;
return checksum == *(u64*)(param_1+0xc0);
}
#pragma optimization_level 4
static inline void cardSumBlock(u8* p, u32* sumOut, u32* invOut) {
    u32 sum = 0;
    u32 inv = 0;
    s32 i;
    for (i = 0; i < 0x18; i++) {
        sum += p[0]; inv += ~p[0];
        sum += p[1]; inv += ~p[1];
        sum += p[2]; inv += ~p[2];
        sum += p[3]; inv += ~p[3];
        sum += p[4]; inv += ~p[4];
        sum += p[5]; inv += ~p[5];
        sum += p[6]; inv += ~p[6];
        sum += p[7]; inv += ~p[7];
        p += 8;
    }
    *sumOut = sum;
    *invOut = inv;
}

extern "C" s32 fn_803BAE68(CARDFileInfo* fileInfo) {
    u8* buf = lbl_8051E2C0;
    s32 result = CARDRead(fileInfo, buf, 0x2000, 0x2000);

    if (result != 0) {
        result = CARDRead(fileInfo, buf, 0x2000, 0x4000);
        if (result != 0) {
            return result;
        }
    }
    *(u8*)(lbl_80529DEC + 0x244) = buf[3];
    *(u8*)(lbl_80529DEC + 0x246) = buf[4];
    return 0;
}

// One save file; the card holds three, at 0xa of each save block.
struct CardSaveRecord {
    u8 pad0[8];
    u32 stageFlags; // 0x8, four per world
    s32 fc;
    s32 f10;
    u16 f14[2];
    u16 stageValues[32]; // 0x18
    u8 f58;
    u8 f59;
    u8 worldFlags; // 0x5a
    u8 f5b;
    u8 f5c[2];
    u8 f5e[2];
    u8 pad60[2];
    u8 worldFlags2; // 0x62
    u8 pad63[2];
    u8 state; // 0x65
    u8 f66;
    u8 f67;
    u8 f68[2];
    u8 pad6a[0xc0 - 0x6a];
    u32 sum; // 0xc0
    u32 inv; // 0xc4
};
static inline bool isRecordBlank(const u8* data) {
    u32 sum = 0;
    for (s32 i = 200; i > 0; i--) {
        sum += *data++;
    }
    return sum == 0;
}
extern "C" s32 fn_803B933C(void* unused, void* slots, s32 idx);
extern "C" u8 gSaveSlots[];
#pragma opt_lifetimes off
extern "C" s32 fn_803BAEF4(CARDFileInfo* fileInfo, void* dst, s32 unused, s32 size) {
    u8 *recA0, *recA1, *recA2, *recB0, *recB1, *recB2;
    s32 vA0, vA1, vA2, vB0, vB1, vB2;
    s32 changed = 0;
    u8* blkA = saveBlock0;
    u8* blkB = saveBlock1;
    s32 result = CARDRead(fileInfo, blkA, 0x2000, 0x2000);
    if (result != 0) {
        return result;
    }
    {
        recA0 = blkA + 0xa;
        u32 inv = 0;
        u32 sum = 0;
        u8* p = recA0;
        for (s32 i = 192; i > 0; i--) {
            u8 value = *p++;
            sum += value;
            inv += ~value;
        }
        u64 checksum = ((u64)sum << 32) | inv;
        vA0 = checksum == *(u64*)(recA0 + 0xc0);
    }
    {
        recA1 = blkA + 0xd2;
        u32 inv = 0;
        u32 sum = 0;
        u8* p = recA1;
        for (s32 i = 192; i > 0; i--) {
            u8 value = *p++;
            sum += value;
            inv += ~value;
        }
        u64 checksum = ((u64)sum << 32) | inv;
        vA1 = checksum == *(u64*)(recA1 + 0xc0);
    }
    {
        recA2 = blkA + 0x19a;
        u32 inv = 0;
        u32 sum = 0;
        u8* p = recA2;
        for (s32 i = 192; i > 0; i--) {
            u8 value = *p++;
            sum += value;
            inv += ~value;
        }
        u64 checksum = ((u64)sum << 32) | inv;
        vA2 = checksum == *(u64*)(recA2 + 0xc0);
    }
    result = CARDRead(fileInfo, blkB, 0x2000, 0x4000);
    if (result != 0) {
        return result;
    }
    {
        recB0 = blkB + 0xa;
        u32 inv = 0;
        u32 sum = 0;
        u8* p = recB0;
        for (s32 i = 192; i > 0; i--) {
            u8 value = *p++;
            sum += value;
            inv += ~value;
        }
        u64 checksum = ((u64)sum << 32) | inv;
        vB0 = checksum == *(u64*)(recB0 + 0xc0);
    }
    {
        recB1 = blkB + 0xd2;
        u32 inv = 0;
        u32 sum = 0;
        u8* p = recB1;
        for (s32 i = 192; i > 0; i--) {
            u8 value = *p++;
            sum += value;
            inv += ~value;
        }
        u64 checksum = ((u64)sum << 32) | inv;
        vB1 = checksum == *(u64*)(recB1 + 0xc0);
    }
    {
        recB2 = blkB + 0x19a;
        u32 inv = 0;
        u32 sum = 0;
        u8* p = recB2;
        for (s32 i = 192; i > 0; i--) {
            u8 value = *p++;
            sum += value;
            inv += ~value;
        }
        u64 checksum = ((u64)sum << 32) | inv;
        vB2 = checksum == *(u64*)(recB2 + 0xc0);
    }

    if (!vA0) {
        if (isRecordBlank(blkA + 0xa)) {
            fn_803B933C(gSaveSlots, blkA + 0xa, 0);
            {
                u8* data = blkA + 0xa;
                u32 inv = 0;
                u32 sum = 0;
                u8* p = data;
                for (s32 i = 192; i > 0; i--) {
                    u8 value = *p++;
                    sum += value;
                    inv += ~value;
                }
                *(u32*)(data + 0xc4) = inv;
                *(u32*)(data + 0xc0) = sum;
            }
            SaveSlot_IsChecksumValid(blkA + 0xa);
        } else if (vB0) {
            memcpy(blkA + 0xa, blkB + 0xa, 200);
            changed = 1;
        }
    } else {
        memcpy(blkB + 0xa, blkA + 0xa, 200);
    }
    if (!vA1) {
        if (isRecordBlank(blkA + 0xd2)) {
            fn_803B933C(gSaveSlots, blkA + 0xa, 1);
            {
                u8* data = blkA + 0xd2;
                u32 inv = 0;
                u32 sum = 0;
                u8* p = data;
                for (s32 i = 192; i > 0; i--) {
                    u8 value = *p++;
                    sum += value;
                    inv += ~value;
                }
                *(u32*)(data + 0xc4) = inv;
                *(u32*)(data + 0xc0) = sum;
            }
            SaveSlot_IsChecksumValid(blkA + 0xd2);
        } else if (vB1) {
            memcpy(blkA + 0xd2, blkB + 0xd2, 200);
            changed = 1;
        }
    } else {
        memcpy(blkB + 0xd2, blkA + 0xd2, 200);
    }
    if (!vA2) {
        if (isRecordBlank(blkA + 0x19a)) {
            fn_803B933C(gSaveSlots, blkA + 0xa, 2);
            {
                u8* data = blkA + 0x19a;
                u32 inv = 0;
                u32 sum = 0;
                u8* p = data;
                for (s32 i = 192; i > 0; i--) {
                    u8 value = *p++;
                    sum += value;
                    inv += ~value;
                }
                *(u32*)(data + 0xc4) = inv;
                *(u32*)(data + 0xc0) = sum;
            }
            SaveSlot_IsChecksumValid(blkA + 0x19a);
        } else if (vB2) {
            memcpy(blkA + 0x19a, blkB + 0x19a, 200);
            changed = 1;
        }
    } else {
        memcpy(blkB + 0x19a, blkA + 0x19a, 200);
    }

    bool ok;
    CARDStat stat;
    CARDGetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &stat);
    if (!(stat.iconAddr == 0 && stat.commentAddr == 0x1c00 && (stat.bannerFormat & 3) == 1 &&
          !(stat.bannerFormat & 4) && (stat.iconFormat & 3) == 1 &&
          (stat.iconFormat >> 2 & 3) == 0 && (stat.iconFormat >> 4 & 3) == 0 &&
          (stat.iconFormat >> 6 & 3) == 0 && (stat.iconFormat >> 8 & 3) == 0 &&
          (stat.iconFormat >> 10 & 3) == 0 && (stat.iconFormat >> 12 & 3) == 0 &&
          (stat.iconFormat >> 14 & 3) == 0 && (stat.iconSpeed & 3) == 3 &&
          (stat.iconSpeed >> 2 & 3) == 0 && (stat.iconSpeed >> 4 & 3) == 0 &&
          (stat.iconSpeed >> 6 & 3) == 0 && (stat.iconSpeed >> 8 & 3) == 0 &&
          (stat.iconSpeed >> 10 & 3) == 0 && (stat.iconSpeed >> 12 & 3) == 0 &&
          (stat.iconSpeed >> 14 & 3) == 0)) {
        ok = false;
    } else {
        ok = true;
    }
    if (!ok) {
        return CARD_RESULT_FATAL_ERROR;
    }
    if (changed) {
        result = CARDWrite(fileInfo, blkA, 0x2000, 0x2000);
        if (result != 0) {
            return result;
        }
        result = CARDWrite(fileInfo, blkA, 0x2000, 0x4000);
        if (result != 0) {
            return result;
        }
    }

    s32 i;
    CardSaveRecord* rec;
    u8 gap;
    u8 dirty;
    s32 j;
    u8 hole;
    s32 k;
    s32 slot;
    for (i = 0; i < 3; i++) {
        gap = 0;
        dirty = 0;
        slot = i;
        slot *= 200;
        rec = (CardSaveRecord*)(slot + 0xa);
        rec = (CardSaveRecord*)(blkA + (s32)rec);
        if (rec->state & 1) {
            if (!(rec->state & 2)) {
                rec->f14[0] = 0;
                gap = 1;
                dirty = 1;
                rec->f14[1] = 0;
                rec->f58 = 0;
                rec->f59 = 0x32;
                rec->f66 = 0;
                rec->f67 = 0;
            }
        } else {
            rec->state = 0;
            gap = 1;
            rec->f14[0] = 0;
            rec->f14[1] = 0;
            rec->f58 = 0;
            rec->f59 = 0x32;
            rec->f66 = 0;
            rec->f67 = 0;
        }
        for (j = 0; j < 8; j++) {
            hole = 0;
            for (k = 0; k < 4; k++) {
                if ((j < 7 && k == 2) || (j == 7 && k == 1)) {
                    rec->stageFlags |= 1 << (j * 4 + k);
                } else if (rec->stageFlags & (1 << (j * 4 + k))) {
                    if (gap == 1) {
                        rec->stageFlags &= ~(1 << (j * 4 + k));
                        dirty = 1;
                    }
                } else if (!gap) {
                    gap = 1;
                    hole = 1;
                }
            }
            if (rec->worldFlags & (u8)(1 << j)) {
                if (j < 7) {
                    if (!(rec->stageFlags & (1 << (j * 4 + 1)))) {
                        rec->worldFlags &= ~(u8)(1 << j);
                        dirty = 1;
                    }
                } else {
                    if (!(rec->stageFlags & (1 << (j * 4 + 2)))) {
                        rec->worldFlags &= ~(u8)(1 << j);
                        dirty = 1;
                    }
                }
            }
            if ((rec->worldFlags2 & (u8)(1 << j)) && gap == 1 && !hole) {
                rec->worldFlags2 &= ~(u8)(1 << j);
                dirty = 1;
            }
        }
        if (rec->fc > 99999) {
            rec->fc = 0;
            dirty = 1;
        }
        if (rec->f10 > 99999) {
            rec->f10 = 99999;
            dirty = 1;
        }
        if (rec->f5b > 1) {
            rec->f5b = 0;
            dirty = 1;
        }
        if (rec->f66 > 99) {
            rec->f66 = 0;
            dirty = 1;
        }
        if (rec->f67 > 1) {
            rec->f67 = 1;
            dirty = 1;
        }
        if (rec->f59 > 0x77) {
            rec->f59 = 0x32;
            dirty = 1;
        }
        if (rec->f58 > 99) {
            rec->f58 = 0;
            dirty = 1;
        }
        for (s32 p = 0; p < 2; p++) {
            if (rec->f14[p] > 999) {
                rec->f14[p] = 999;
                dirty = 1;
            }
            if (rec->f5c[p] > 1) {
                if (p == 0) {
                    rec->f5c[p] = 1;
                } else {
                    rec->f5c[p] = 0;
                }
                dirty = 1;
            }
            if (rec->f5e[p] > 1) {
                rec->f5e[p] = 0;
                dirty = 1;
            }
            if (rec->f68[p] > 1) {
                rec->f68[p] = 1;
                dirty = 1;
            }
        }
        for (s32 q = 0; q < 32; q++) {
            if (rec->stageValues[q] > 99999) {
                rec->stageValues[q] = 0;
                dirty = 1;
            }
        }
        if (dirty) {
            SaveSlot_IsChecksumValid((u8*)rec);
        }
    }

    memcpy(dst, blkA + 0xa, size);
    *(u16*)(lbl_8051C1A0 + 0x2000) = *(u16*)blkA;
    u64 serial;
    CARDGetSerialNo(lbl_8051C1A0[0x1ff4], &serial);
    if (serial != *(u64*)(lbl_8051C1A0 + 0x1ff8)) {
        memcpy(saveData0, blkA + 0x262, 0x1d4c);
        memcpy(saveData1, blkB + 0x262, 0x1d4c);
    }
    *(u64*)(lbl_8051C1A0 + 0x1ff8) = serial;
    return 0;
}
struct SaveCardFile {
    CARDFileInfo info;

    s32 write(void* buf, s32 length, s32 offset) { return CARDWrite(&info, buf, length, offset); }
    s32 read(void* buf, s32 length, s32 offset) { return CARDRead(&info, buf, length, offset); }
};
// Whether the save file's banner and icon are set up the way saveSetStatus leaves them.
static inline bool saveCheckStatus(CARDFileInfo* fileInfo) {
    CARDStat stat;
    CARDGetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &stat);
    if (!(stat.iconAddr == 0 && stat.commentAddr == 0x1c00 && (stat.bannerFormat & 3) == 1 &&
          !(stat.bannerFormat & 4) && (stat.iconFormat & 3) == 1 &&
          (stat.iconFormat >> 2 & 3) == 0 && (stat.iconFormat >> 4 & 3) == 0 &&
          (stat.iconFormat >> 6 & 3) == 0 && (stat.iconFormat >> 8 & 3) == 0 &&
          (stat.iconFormat >> 10 & 3) == 0 && (stat.iconFormat >> 12 & 3) == 0 &&
          (stat.iconFormat >> 14 & 3) == 0 && (stat.iconSpeed & 3) == 3 &&
          (stat.iconSpeed >> 2 & 3) == 0 && (stat.iconSpeed >> 4 & 3) == 0 &&
          (stat.iconSpeed >> 6 & 3) == 0 && (stat.iconSpeed >> 8 & 3) == 0 &&
          (stat.iconSpeed >> 10 & 3) == 0 && (stat.iconSpeed >> 12 & 3) == 0 &&
          (stat.iconSpeed >> 14 & 3) == 0)) {
        return false;
    }
    return true;
}
static inline void saveSetStatus(CARDFileInfo* fileInfo) {
    CARDStat stat;
    CARDGetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &stat);
    CARDSetIconFormat(&stat, 0, 1);
    CARDSetIconSpeed(&stat, 0, 3);
    CARDSetBannerFormat(&stat, 1);
    CARDSetIconFormat(&stat, 1, 0);
    CARDSetIconSpeed(&stat, 1, 0);
    CARDSetIconFormat(&stat, 2, 0);
    CARDSetIconSpeed(&stat, 2, 0);
    CARDSetIconFormat(&stat, 3, 0);
    CARDSetIconSpeed(&stat, 3, 0);
    CARDSetIconFormat(&stat, 4, 0);
    CARDSetIconSpeed(&stat, 4, 0);
    CARDSetIconFormat(&stat, 5, 0);
    CARDSetIconSpeed(&stat, 5, 0);
    CARDSetIconFormat(&stat, 6, 0);
    CARDSetIconSpeed(&stat, 6, 0);
    stat.iconAddr = 0;
    stat.commentAddr = 0x1c00;
    CARDSetIconAnim(&stat, 0);
    CARDSetIconFormat(&stat, 7, 0);
    CARDSetIconSpeed(&stat, 7, 0);
    CARDSetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &stat);
}
static inline s32 saveWriteFile(CARDFileInfo* fileInfo, void* src, u32 size) {
    OSCalendarTime cal;
    CARDStat stat;
    CARDStat tailStat;
    s32 result;
    bool valid;
    u32 chk0;
    u32 chk1;

    snprintf((char*)saveBanner + 0x1c00, 0x20, "Four Swords Adventures");
    OSTicksToCalendarTime(OSGetTime(), &cal);
    snprintf((char*)saveBanner + 0x1c20, 0x20, "%d/%d Save Data", cal.mon + 1, cal.mday);
    u8* res0 = (u8*)GetSharedArchiveResource(0x54494D47, "kk_diskbanner_01.bti");
    u8* res1 = (u8*)GetSharedArchiveResource(0x54494D47, "kk_ipl_icon_01.bti");
    memcpy(saveBanner, res0 + *(const s32*)(res0 + 0x1c), *(const u16*)(res0 + 0xa) * 2 + 0xc00);
    memcpy(saveBanner + 0xe00, res1 + *(const s32*)(res1 + 0x1c), *(const u16*)(res1 + 0xa) * 2 + 0x400);
    s32 bannerResult = CARDWrite(fileInfo, saveBanner, 0x2000, 0);
    if (bannerResult != 0) {
        return bannerResult;
    }
    CARDGetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &stat);
    if (!(stat.iconAddr == 0 && stat.commentAddr == 0x1c00 && (stat.bannerFormat & 3) == 1 &&
        !(stat.bannerFormat & 4) && (stat.iconFormat & 3) == 1 &&
        (stat.iconFormat >> 2 & 3) == 0 && (stat.iconFormat >> 4 & 3) == 0 &&
        (stat.iconFormat >> 6 & 3) == 0 && (stat.iconFormat >> 8 & 3) == 0 &&
        (stat.iconFormat >> 10 & 3) == 0 && (stat.iconFormat >> 12 & 3) == 0 &&
        (stat.iconFormat >> 14 & 3) == 0 && (stat.iconSpeed & 3) == 3 &&
        (stat.iconSpeed >> 2 & 3) == 0 && (stat.iconSpeed >> 4 & 3) == 0 &&
        (stat.iconSpeed >> 6 & 3) == 0 && (stat.iconSpeed >> 8 & 3) == 0 &&
        (stat.iconSpeed >> 10 & 3) == 0 && (stat.iconSpeed >> 12 & 3) == 0 &&
        (stat.iconSpeed >> 14 & 3) == 0)) {
        valid = false;
    } else {
        valid = true;
    }
    if (!valid) {
        memset(saveBlock0, 0, 0x2000);
        s32 clear0 = CARDWrite(fileInfo, saveBlock0, 0x2000, 0x2000);
        if (clear0 != 0) {
            return clear0;
        }
        s32 clear1 = CARDWrite(fileInfo, saveBlock0, 0x2000, 0x4000);
        if (clear1 != 0) {
            return clear1;
        }
        memset(saveData0, 0, 0x1d4c);
        memset(saveData1, 0, 0x1d4c);
    }
    u16* buf0 = (u16*)saveBlock0;
    u16* buf1 = (u16*)saveBlock1;
    *buf0 = 0;
    *buf1 = 0;
    memcpy((u8*)buf0 + 0xa, src, size);
    memcpy((u8*)buf1 + 0xa, src, size);
    memcpy((u8*)buf0 + 0x262, saveData0, 0x1d4c);
    memcpy((u8*)buf1 + 0x262, saveData1, 0x1d4c);
    ((u8*)buf0)[2] = ((u8*)buf1)[2] = lbl_80529DEC[0x245];
    ((u8*)buf0)[3] = ((u8*)buf1)[3] = lbl_80529DEC[0x244];
    ((u8*)buf0)[4] = ((u8*)buf1)[4] = lbl_80529DEC[0x246];

    {
        s32 sum = 0;
        chk0 = 0;
        const u16* p = buf0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            chk0 = (chk0 + ~value) & 0xffff;
        }
        chk0 = (sum << 16) | (chk0 & 0xffff);
        *(u32*)((u8*)buf0 + 0x1ffc) = chk0;
    }
    {
        s32 sum = 0;
        chk1 = 0;
        const u16* p = buf1;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            chk1 = (chk1 + ~value) & 0xffff;
        }
        chk1 = (sum << 16) | (chk1 & 0xffff);
        *(u32*)((u8*)buf1 + 0x1ffc) = chk1;
    }

    s32 write0 = CARDWrite(fileInfo, saveBlock0, 0x2000, 0x2000);
    if (write0 != 0) {
        return write0;
    }
    s32 read0 = CARDRead(fileInfo, saveBlock0, 0x2000, 0x2000);
    if (read0 != 0) {
        return read0;
    }
    {
        const u16* p = (const u16*)saveBlock0;
        u32 check = 0;
        s32 sum = 0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            check = (check + ~value) & 0xffff;
        }
        check = (sum << 16) | (check & 0xffff);
        if (chk0 != check) {
            return read0;
        }
    }
    s32 write1 = CARDWrite(fileInfo, saveBlock1, 0x2000, 0x4000);
    if (write1 != 0) {
        return write1;
    }
    result = CARDRead(fileInfo, saveBlock1, 0x2000, 0x4000);
    if (result != 0) {
        return result;
    }
    {
        const u16* p = (const u16*)saveBlock1;
        u32 check = 0;
        s32 sum = 0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            check = (check + ~value) & 0xffff;
        }
        check = (sum << 16) | (check & 0xffff);
        if (chk1 != check) {
            return result;
        }
    }
    CARDGetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &tailStat);
    CARDSetIconFormat(&tailStat, 0, 1);
    CARDSetIconSpeed(&tailStat, 0, 3);
    CARDSetBannerFormat(&tailStat, 1);
    for (int i = 1; i < 7; i++) {
        CARDSetIconFormat(&tailStat, i, 0);
        CARDSetIconSpeed(&tailStat, i, 0);
    }
    tailStat.iconAddr = 0;
    tailStat.commentAddr = 0x1c00;
    CARDSetIconAnim(&tailStat, 0);
    CARDSetIconFormat(&tailStat, 7, 0);
    CARDSetIconSpeed(&tailStat, 7, 0);
    CARDSetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &tailStat);
    return result;
}
static inline s32 saveCommit(CARDFileInfo* fileInfo) {
    CARDStat tailStat;
    s32 result;
    u32 chk0;
    u32 chk1;
    u16* buf0 = (u16*)saveBlock0;
    u16* buf1 = (u16*)saveBlock1;
    {
        s32 sum = 0;
        chk0 = 0;
        const u16* p = buf0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            chk0 = (chk0 + ~value) & 0xffff;
        }
        chk0 = (sum << 16) | (chk0 & 0xffff);
        *(u32*)((u8*)buf0 + 0x1ffc) = chk0;
    }
    {
        s32 sum = 0;
        chk1 = 0;
        const u16* p = buf1;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            chk1 = (chk1 + ~value) & 0xffff;
        }
        chk1 = (sum << 16) | (chk1 & 0xffff);
        *(u32*)((u8*)buf1 + 0x1ffc) = chk1;
    }

    s32 write0 = CARDWrite(fileInfo, saveBlock0, 0x2000, 0x2000);
    if (write0 != 0) {
        return write0;
    }
    s32 read0 = CARDRead(fileInfo, saveBlock0, 0x2000, 0x2000);
    if (read0 != 0) {
        return read0;
    }
    {
        const u16* p = (const u16*)saveBlock0;
        u32 check = 0;
        s32 sum = 0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            check = (check + ~value) & 0xffff;
        }
        check = (sum << 16) | (check & 0xffff);
        if (chk0 != check) {
            return read0;
        }
    }
    s32 write1 = CARDWrite(fileInfo, saveBlock1, 0x2000, 0x4000);
    if (write1 != 0) {
        return write1;
    }
    result = CARDRead(fileInfo, saveBlock1, 0x2000, 0x4000);
    if (result != 0) {
        return result;
    }
    {
        const u16* p = (const u16*)saveBlock1;
        u32 check = 0;
        s32 sum = 0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            check = (check + ~value) & 0xffff;
        }
        check = (sum << 16) | (check & 0xffff);
        if (chk1 != check) {
            return result;
        }
    }
    CARDGetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &tailStat);
    CARDSetIconFormat(&tailStat, 0, 1);
    CARDSetIconSpeed(&tailStat, 0, 3);
    CARDSetBannerFormat(&tailStat, 1);
    for (int i = 1; i < 7; i++) {
        CARDSetIconFormat(&tailStat, i, 0);
        CARDSetIconSpeed(&tailStat, i, 0);
    }
    tailStat.iconAddr = 0;
    tailStat.commentAddr = 0x1c00;
    CARDSetIconAnim(&tailStat, 0);
    CARDSetIconFormat(&tailStat, 7, 0);
    CARDSetIconSpeed(&tailStat, 7, 0);
    CARDSetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &tailStat);
    return result;
}
extern "C" s32 fn_803BBF08(CARDFileInfo* fileInfo, void* src, s32 unused, s32 size) {
    OSCalendarTime cal;
    CARDStat stat;
    CARDStat tailStat;
    s32 result;
    bool valid;
    u32 chk0;
    u32 chk1;

    snprintf((char*)saveBanner + 0x1c00, 0x20, "Four Swords Adventures");
    OSTicksToCalendarTime(OSGetTime(), &cal);
    snprintf((char*)saveBanner + 0x1c20, 0x20, "%d/%d Save Data", cal.mon + 1, cal.mday);
    u8* res0 = (u8*)GetSharedArchiveResource(0x54494D47, "kk_diskbanner_01.bti");
    u8* res1 = (u8*)GetSharedArchiveResource(0x54494D47, "kk_ipl_icon_01.bti");
    memcpy(saveBanner, res0 + *(const s32*)(res0 + 0x1c), *(const u16*)(res0 + 0xa) * 2 + 0xc00);
    memcpy(saveBanner + 0xe00, res1 + *(const s32*)(res1 + 0x1c), *(const u16*)(res1 + 0xa) * 2 + 0x400);
    s32 bannerResult = CARDWrite(fileInfo, saveBanner, 0x2000, 0);
    if (bannerResult != 0) {
        return bannerResult;
    }
    CARDGetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &stat);
    if (!(stat.iconAddr == 0 && stat.commentAddr == 0x1c00 && (stat.bannerFormat & 3) == 1 &&
        !(stat.bannerFormat & 4) && (stat.iconFormat & 3) == 1 &&
        (stat.iconFormat >> 2 & 3) == 0 && (stat.iconFormat >> 4 & 3) == 0 &&
        (stat.iconFormat >> 6 & 3) == 0 && (stat.iconFormat >> 8 & 3) == 0 &&
        (stat.iconFormat >> 10 & 3) == 0 && (stat.iconFormat >> 12 & 3) == 0 &&
        (stat.iconFormat >> 14 & 3) == 0 && (stat.iconSpeed & 3) == 3 &&
        (stat.iconSpeed >> 2 & 3) == 0 && (stat.iconSpeed >> 4 & 3) == 0 &&
        (stat.iconSpeed >> 6 & 3) == 0 && (stat.iconSpeed >> 8 & 3) == 0 &&
        (stat.iconSpeed >> 10 & 3) == 0 && (stat.iconSpeed >> 12 & 3) == 0 &&
        (stat.iconSpeed >> 14 & 3) == 0)) {
        valid = false;
    } else {
        valid = true;
    }
    if (!valid) {
        memset(saveBlock0, 0, 0x2000);
        s32 clear0 = CARDWrite(fileInfo, saveBlock0, 0x2000, 0x2000);
        if (clear0 != 0) {
            return clear0;
        }
        s32 clear1 = CARDWrite(fileInfo, saveBlock0, 0x2000, 0x4000);
        if (clear1 != 0) {
            return clear1;
        }
        memset(saveData0, 0, 0x1d4c);
        memset(saveData1, 0, 0x1d4c);
    }
    u16* buf0 = (u16*)saveBlock0;
    u16* buf1 = (u16*)saveBlock1;
    *buf0 = 0;
    *buf1 = 0;
    memcpy((u8*)buf0 + 0xa, src, size);
    memcpy((u8*)buf1 + 0xa, src, size);
    memcpy((u8*)buf0 + 0x262, saveData0, 0x1d4c);
    memcpy((u8*)buf1 + 0x262, saveData1, 0x1d4c);
    ((u8*)buf0)[2] = ((u8*)buf1)[2] = lbl_80529DEC[0x245];
    ((u8*)buf0)[3] = ((u8*)buf1)[3] = lbl_80529DEC[0x244];
    ((u8*)buf0)[4] = ((u8*)buf1)[4] = lbl_80529DEC[0x246];

    {
        s32 sum = 0;
        chk0 = 0;
        const u16* p = buf0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            chk0 = (chk0 + ~value) & 0xffff;
        }
        chk0 = (sum << 16) | (chk0 & 0xffff);
        *(u32*)((u8*)buf0 + 0x1ffc) = chk0;
    }
    {
        s32 sum = 0;
        chk1 = 0;
        const u16* p = buf1;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            chk1 = (chk1 + ~value) & 0xffff;
        }
        chk1 = (sum << 16) | (chk1 & 0xffff);
        *(u32*)((u8*)buf1 + 0x1ffc) = chk1;
    }

    s32 write0 = CARDWrite(fileInfo, saveBlock0, 0x2000, 0x2000);
    if (write0 != 0) {
        return write0;
    }
    s32 read0 = CARDRead(fileInfo, saveBlock0, 0x2000, 0x2000);
    if (read0 != 0) {
        return read0;
    }
    {
        const u16* p = (const u16*)saveBlock0;
        u32 check = 0;
        s32 sum = 0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            check = (check + ~value) & 0xffff;
        }
        check = (sum << 16) | (check & 0xffff);
        if (chk0 != check) {
            return read0;
        }
    }
    s32 write1 = CARDWrite(fileInfo, saveBlock1, 0x2000, 0x4000);
    if (write1 != 0) {
        return write1;
    }
    result = CARDRead(fileInfo, saveBlock1, 0x2000, 0x4000);
    if (result != 0) {
        return result;
    }
    {
        const u16* p = (const u16*)saveBlock1;
        u32 check = 0;
        s32 sum = 0;
        for (s32 i = 0xffe; i > 0; i--) {
            u16 value = *p++;
            sum += value;
            check = (check + ~value) & 0xffff;
        }
        check = (sum << 16) | (check & 0xffff);
        if (chk1 != check) {
            return result;
        }
    }
    CARDGetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &tailStat);
    CARDSetIconFormat(&tailStat, 0, 1);
    CARDSetIconSpeed(&tailStat, 0, 3);
    CARDSetBannerFormat(&tailStat, 1);
    for (int i = 1; i < 7; i++) {
        CARDSetIconFormat(&tailStat, i, 0);
        CARDSetIconSpeed(&tailStat, i, 0);
    }
    tailStat.iconAddr = 0;
    tailStat.commentAddr = 0x1c00;
    CARDSetIconAnim(&tailStat, 0);
    CARDSetIconFormat(&tailStat, 7, 0);
    CARDSetIconSpeed(&tailStat, 7, 0);
    CARDSetStatus(lbl_8051C1A0[0x1ff4], fileInfo->fileNo, &tailStat);
    return result;
}
extern "C" void __ct__17JASGenericMemPoolFv(void*);
extern "C" void __register_global_object(void*, void (*)(void*), void*);
extern "C" void __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv(void*);
extern "C" void __dt__35JASMemPool_MultiThreaded_8JASTrackFv(void*);
extern "C" void __dt__38JASMemPool_MultiThreaded_10JASChannelFv(void*);
extern "C" void __dt__29JASMemPool_15JASPoolObj3_FSAFv(void*);
extern "C" void __dt__29JASMemPool_15JASPoolObj4_FSAFv(void*);
extern "C" void __dt__22JASMemPool_9JAIStreamFv(void*);
extern "C" void __dt__27JASMemPool_13JAISoundChildFv(void*);
extern "C" void __dt__19JASMemPool_6JAISeqFv(void*);
extern "C" void __dt__18JASMemPool_5JAISeFv(void*);
extern "C" char memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr[];
extern "C" char __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr;
extern "C" char memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack[];
extern "C" char __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack;
extern "C" char memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel[];
extern "C" char __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj3_FSA[];
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA;
extern "C" char memPool___37JASPoolAllocObject_15JASPoolObj4_FSA[];
extern "C" char __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA;
extern "C" char memPool___30JASPoolAllocObject_9JAIStream[];
extern "C" char __init__memPool___30JASPoolAllocObject_9JAIStream;
extern "C" char memPool___35JASPoolAllocObject_13JAISoundChild[];
extern "C" char __init__memPool___35JASPoolAllocObject_13JAISoundChild;
extern "C" char memPool___27JASPoolAllocObject_6JAISeq[];
extern "C" char __init__memPool___27JASPoolAllocObject_6JAISeq;
extern "C" char memPool___26JASPoolAllocObject_5JAISe[];
extern "C" char __init__memPool___26JASPoolAllocObject_5JAISe;
extern "C" void fn_803BC4C8(void) {
    static u32 c0[3], c1[3], c2[3], c3[3], c4[3], c5[3], c6[3], c7[3], c8[3];
    if (__init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr == 0) {
        __ct__17JASGenericMemPoolFv(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr);
        __register_global_object(memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr, __dt__50JASMemPool_MultiThreaded_Q28JASTrack11TChannelMgrFv, c0);
        __init__memPool___58JASPoolAllocObject_MultiThreaded_Q28JASTrack11TChannelMgr = 1;
    }
    if (__init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack == 0) {
        __ct__17JASGenericMemPoolFv(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack);
        __register_global_object(memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack, __dt__35JASMemPool_MultiThreaded_8JASTrackFv, c1);
        __init__memPool___43JASPoolAllocObject_MultiThreaded_8JASTrack = 1;
    }
    if (__init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel == 0) {
        __ct__17JASGenericMemPoolFv(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel);
        __register_global_object(memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel, __dt__38JASMemPool_MultiThreaded_10JASChannelFv, c2);
        __init__memPool___46JASPoolAllocObject_MultiThreaded_10JASChannel = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj3_FSA, __dt__29JASMemPool_15JASPoolObj3_FSAFv, c3);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj3_FSA = 1;
    }
    if (__init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA == 0) {
        __ct__17JASGenericMemPoolFv(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA);
        __register_global_object(memPool___37JASPoolAllocObject_15JASPoolObj4_FSA, __dt__29JASMemPool_15JASPoolObj4_FSAFv, c4);
        __init__memPool___37JASPoolAllocObject_15JASPoolObj4_FSA = 1;
    }
    if (__init__memPool___30JASPoolAllocObject_9JAIStream == 0) {
        __ct__17JASGenericMemPoolFv(memPool___30JASPoolAllocObject_9JAIStream);
        __register_global_object(memPool___30JASPoolAllocObject_9JAIStream, __dt__22JASMemPool_9JAIStreamFv, c5);
        __init__memPool___30JASPoolAllocObject_9JAIStream = 1;
    }
    if (__init__memPool___35JASPoolAllocObject_13JAISoundChild == 0) {
        __ct__17JASGenericMemPoolFv(memPool___35JASPoolAllocObject_13JAISoundChild);
        __register_global_object(memPool___35JASPoolAllocObject_13JAISoundChild, __dt__27JASMemPool_13JAISoundChildFv, c6);
        __init__memPool___35JASPoolAllocObject_13JAISoundChild = 1;
    }
    if (__init__memPool___27JASPoolAllocObject_6JAISeq == 0) {
        __ct__17JASGenericMemPoolFv(memPool___27JASPoolAllocObject_6JAISeq);
        __register_global_object(memPool___27JASPoolAllocObject_6JAISeq, __dt__19JASMemPool_6JAISeqFv, c7);
        __init__memPool___27JASPoolAllocObject_6JAISeq = 1;
    }
    if (__init__memPool___26JASPoolAllocObject_5JAISe == 0) {
        __ct__17JASGenericMemPoolFv(memPool___26JASPoolAllocObject_5JAISe);
        __register_global_object(memPool___26JASPoolAllocObject_5JAISe, __dt__18JASMemPool_5JAISeFv, c8);
        __init__memPool___26JASPoolAllocObject_5JAISe = 1;
    }
}

