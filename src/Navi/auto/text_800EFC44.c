#include "types.h"
#include "Navi/d_save.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x800efc44-0x800f2894 (21 functions). split_file divides it into the game's real files.

extern void* lbl_80222428[];
extern "C" void fn_8015AB1C(void* ptr);
extern void* lbl_8028C4BC[];
extern u8 lbl_802BB0FC[];
extern "C" s32 fn_8002185C(void);
extern "C" void* memcpy(void* dst, const void* src, unsigned long n);
extern "C" s64 OSGetTime(void);
extern "C" void fn_801E445C(const char* fmt, ...);
extern "C" void fn_800EFC44(void* buf);
extern u8 lbl_802B7CA0[];
extern char lbl_8028BFCC[];
extern char lbl_8028BFDC[];
extern char lbl_8028BFEC[];

struct SaveSlot_800F0C44 {
    u8 data[0x9c4];
};

struct SaveMgr_800F0C44 {
    u8 pad[0x258];
    SaveSlot_800F0C44 slots[1];
};
/**
 * Finds the place (from 0) a new score takes in one of a course's rankings, behind the scores that are as good.
 * Returns -1 if it doesn't get in; it has to beat the last place for that.
 */
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800F0044(NaviSaveData* save, int ranking, int course, int place, u16 score, u8 name0, u8 name1, u8 flags, u8 hi, u8 lo) {
    for (int i = NAVI_RANKING_PLACE_NUM - 2; i >= place; --i) {
        save->rankingScores[ranking][course][i + 1] = save->rankingScores[ranking][course][i];
        save->rankingNames[ranking][course][i + 1][0] = save->rankingNames[ranking][course][i][0];
        save->rankingNames[ranking][course][i + 1][1] = save->rankingNames[ranking][course][i][1];
        save->unk_0x7D4[ranking][course][i + 1] = save->unk_0x7D4[ranking][course][i];
        if (ranking == 1) {
            save->unk_0x8C4[course][i + 1] = save->unk_0x8C4[course][i];
        }
    }
    save->rankingScores[ranking][course][place] = score;
    save->rankingNames[ranking][course][place][0] = name0;
    save->rankingNames[ranking][course][place][1] = name1;
    save->unk_0x7D4[ranking][course][place] = flags;
    if (ranking == 1) {
        save->unk_0x8C4[course][place] = ((hi & 0xf) << 4) | (lo & 0xf);
    }
}
#pragma pop

extern "C" int NaviSave_getRankingPlace(NaviSaveData* save, int ranking, int course, u16 score) {
    if (score <= save->rankingScores[ranking][course][NAVI_RANKING_PLACE_NUM - 1]) return -1;
    if (score > save->rankingScores[ranking][course][0]) return 0;
    for (int place = NAVI_RANKING_PLACE_NUM - 1; place >= 0; --place) {
        if (save->rankingScores[ranking][course][place] >= score) return place + 1;
    }
}

extern "C" s32 fn_800F0C44(void* param_1, s32 p, s32 idx) {
    p += idx * 0x9c4;
    memcpy((void*)(p + 0x258), lbl_802B7CA0, 0x9b8);
    *(s64*)(p + 0x258) = OSGetTime();
    fn_801E445C(lbl_8028BFCC, 0x9b8);
    return 0;
}

extern "C" s32 fn_800F0CB4(void* param_1, s32 p, s32 idx) {
    p += idx * 0x9c4;
    memcpy(lbl_802B7CA0, (void*)(p + 0x258), 0x9b8);
    fn_801E445C(lbl_8028BFDC, 0x9b8);
    return 0;
}

extern "C" s32 fn_800F0D04(void* param_1, s32 p, s32 idx) {
    u8 buf[0x9b8];
    p += idx * 0x9c4;
    fn_800EFC44(buf);
    memcpy((void*)(p + 0x258), buf, 0x9b8);
    fn_801E445C(lbl_8028BFEC, 0x9b8);
    return 0;
}

extern "C" s32 fn_800F0D64(u8* p) {
    s32 n = 0;
    u32 s = 0;
    u32 m = 3;
    s32 i;
    for (i = 0; i < 2; i++) {
        if (*(u32*)(p + 0x3f0) & (m << s)) n++;
        s += 2;
        if (*(u32*)(p + 0x3f0) & (m << s)) n++;
        s += 2;
        if (*(u32*)(p + 0x3f0) & (m << s)) n++;
        s += 2;
        if (*(u32*)(p + 0x3f0) & (m << s)) n++;
        s += 2;
        if (*(u32*)(p + 0x3f0) & (m << s)) n++;
        s += 2;
        if (*(u32*)(p + 0x3f0) & (m << s)) n++;
        s += 2;
    }
    return n;
}

extern "C" s32 fn_800F0E14(u8* p, u32 idx) {
    u32 v = (*(u32*)(p + 0x3f0) >> (idx * 2)) & 3;
    u32 bit = 1;
    s32 n = 0;
    if (v & bit) {
        n = 1;
        bit <<= 1;
        if (v & bit) {
            n++;
        }
    }
    return n;
}

extern "C" u16 fn_800F0E58(u8* p) {
    if (lbl_802BB0FC[0xee] != 0) {
        return *(u16*)(p + 0x412) & 0x100;
    }
    if (fn_8002185C() <= 1) {
        return *(u16*)(p + 0x412) & 0x40;
    }
    return *(u16*)(p + 0x412) & 0x80;
}

extern "C" void fn_800F0EC0(u8* p) {
    if (lbl_802BB0FC[0xee] != 0) {
        *(u16*)(p + 0x412) |= 0x100;
        return;
    }
    if (fn_8002185C() <= 1) {
        *(u16*)(p + 0x412) |= 0x40;
    } else {
        *(u16*)(p + 0x412) |= 0x80;
    }
}

extern u8 lbl_802C5890[];
extern s32 lbl_802FF1F8;
extern s32 lbl_802FF1FC;
extern u8 lbl_802C5A18[];
extern "C" void fn_800F0F34(u8* p) {
    *(s32*)(p + 0xd0) = 0;
    *(s32*)(p + 0xd8) = 0;
    lbl_802C5890[0x0] = 0;
    lbl_802C5890[0x1] = 0;
    lbl_802C5890[0x2] = 0;
    lbl_802C5890[0x3] = 0;
    lbl_802C5890[0x4] = 0;
    lbl_802C5890[0x5] = 0;
    lbl_802C5890[0x6] = 0;
    lbl_802C5890[0x7] = 0;
    lbl_802C5890[0x8] = 0;
    lbl_802C5890[0x9] = 0;
    lbl_802C5890[0xa] = 0;
    lbl_802C5890[0xb] = 0;
    lbl_802C5890[0xc] = 0;
    lbl_802C5890[0xd] = 0;
    lbl_802C5890[0xe] = 0;
    lbl_802C5890[0xf] = 0;
    lbl_802C5890[0x10] = 0;
    lbl_802C5890[0x11] = 0;
    lbl_802C5890[0x12] = 0;
    lbl_802C5890[0x13] = 0;
    lbl_802FF1F8 = 0;
    lbl_802FF1FC = 0;
}

static inline void setPoint_800F1C74(s16* pos, s16 x, s16 y) {
    pos[0] = x;
    pos[1] = y;
}
extern u16 (*lbl_8028C410[])[2];
extern s16 (*lbl_8028C440[])[2];
extern "C" void fn_8009D0D8(s16*);
extern "C" u8 fn_800F2790(void*, s16*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800F1C74(u8* p, int stage) {
    int i;
    u16 (*entry)[2] = lbl_8028C410[stage];
    s16 (*base)[2] = lbl_8028C440[stage];
    for (i = 0; i < 16; entry++, i++) {
        u16 index = (*entry)[0];
        if (index == 0xff) break;
        s16 pos[2];
        setPoint_800F1C74(pos, base[index][0], base[index][1]);
        u16 offset = (*entry)[1];
        s16 delta[2];
        delta[0] = (offset & 63) * 8;
        delta[1] = ((offset >> 8) & 63) * 8;
        pos[0] += delta[0];
        pos[1] += delta[1];
        setPoint_800F1C74((s16*)(p + 8 + i*4), pos[0], pos[1]);
        fn_8009D0D8(pos);
        setPoint_800F1C74((s16*)(p + 0x48 + i*4), pos[0], pos[1]);
        s16 copy[2];
        copy[0] = pos[0];
        copy[1] = pos[1];
        p[0xfc+i] = fn_800F2790(p, copy);
        p[0x10c+i] = 0;
    }
    *(int*)(p + 0xcc) = i;
}

extern u32 lbl_802FC710;
extern "C" int fn_800F1D78(u8* p) {
    int total[9], available[9];
    int count = 0, groups = 0;
    int result, pick;
    int i, j;
    for (i = 0; i < 9; i++) {
        total[i] = 0;
        available[i] = 0;
    }
    for (i = 0; i < *(int*)(p + 0xcc); i++) {
        if (!(p[0xec + i] & 3)) {
            for (j = 0; j < *(int*)(p + 0xcc); j++) {
                if ((p[0xec + j] & 3) &&
                    *(s16*)(p + i * 4 + 8) == *(s16*)(p + j * 4 + 8) &&
                    *(s16*)(p + i * 4 + 10) == *(s16*)(p + j * 4 + 10)) {
                    p[0xec + i] |= 4;
                }
            }
        }
    }
    for (i = 0; i < *(int*)(p + 0xcc); i++) {
        total[p[0xfc + i]]++;
        if (!(p[0xec + i] & 7)) {
            count++;
            available[p[0xfc + i]]++;
        }
    }
    for (i = 0; i < 9; i++) {
        if (total[i] && total[i] == available[i]) groups++;
    }
    if (groups) {
        pick = (groups * ((lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223) & 0x7fff)) >> 15;
        for (i = 0; i < 9; i++) {
            if (total[i] && total[i] == available[i]) {
                if (pick) {
                    pick--;
                    continue;
                }
                pick = (total[i] * ((lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223) & 0x7fff)) >> 15;
                for (j = 0; j < *(int*)(p + 0xcc); j++) {
                    int group = p[0xfc + j];
                    if (group == i) {
                        if (pick) {
                            pick--;
                        } else {
                            result = j;
                            goto done;
                        }
                    }
                }
            }
        }
    }
    pick = (count * ((lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223) & 0x7fff)) >> 15;
    for (i = 0; i < *(int*)(p + 0xcc); i++) {
        if (!(p[0xec + i] & 7)) {
            if (pick) {
                pick--;
            } else {
                result = i;
                goto done;
            }
        }
    }
    result = 0;
done:
    for (i = 0; i < *(int*)(p + 0xcc); i++) {
        p[0xec + i] &= ~4;
    }
    return result;
}

#pragma pop
extern "C" u8 fn_800F26B0(u8* param_1, s32 param_2) {
    s32 v = *(s32*)(param_1 + 0xd8);
    s32 r = v % 5;
    s32 i;
    for (i = 0; i < 5; i++, param_1 += 8) {
        if (*(s32*)(param_1 + 0x8c) == param_2) {
            s32 t = v + (i - r);
            s32 q;
            if (i < r) {
                t += 5;
            }
            q = t / 10;
            return (u8)((q << 4) + (t - q * 10));
        }
    }
    return 0;
}

extern "C" u8 fn_800F2750(u8* param_1, s32 param_2) {
    s32 v = *(s32*)(param_1 + 0xd8);
    s32 r = v % 5;
    s32 t = v + (param_2 - r);
    if (param_2 < r) {
        t += 5;
    }
    return t;
}

extern "C" u8 fn_800F2790(void* param_1, s16* param_2) {
    s16 sVar1 = param_2[0] - 0xe00;
    u8 uVar2 = lbl_802B7CA0[0x1419];
    s16 sVar2 = param_2[1] - 0x2c00;
    param_2[0] = sVar1;
    param_2[1] = sVar2;
    if (sVar1 < 0) {
        param_2[0] = 0;
    } else if (sVar1 >= 0x600) {
        param_2[0] = 0x5ff;
    }
    if (param_2[1] < 0) {
        param_2[1] = 0;
    } else if (param_2[1] >= 0x400) {
        param_2[1] = 0x3ff;
    }
    return (s32)param_2[0] / ((s16*)lbl_802C5A18)[uVar2 * 2] + ((s32)param_2[1] / ((s16*)lbl_802C5A18)[uVar2 * 2 + 1]) * 2;
}

extern "C" void* fn_800F2838(void* ptr, s16 param_2) {
    if (ptr != nullptr) {
        *(void**)ptr = lbl_8028C4BC;
        if (ptr != nullptr) {
            *(void**)ptr = lbl_80222428;
        }
        if (param_2 > 0) {
            fn_8015AB1C(ptr);
        }
    }
    return ptr;
}
