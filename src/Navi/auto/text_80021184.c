#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80021184-0x800226e8 (25 functions). split_file divides it into the game's real files.

extern "C" void fn_8011526C(void);
extern "C" void fn_800632A8(void*, s32);
extern "C" void fn_8006058C(void*, s32);
extern "C" void fn_80020304(void);
extern "C" void fn_80020344(void);
extern "C" void fn_801E0D40(void*, void*, s32, s32);
extern "C" void fn_8015AB1C(void*);
extern "C" void* fn_800638A4(void*, void*, void*, s32);
extern "C" void fn_80010A58(void*, void*, void*, f32, f32, f32, f32);
extern u8 lbl_802B7CA0[];
extern u8 lbl_802BB0FC[];
extern "C" void* fn_80021184(void* p, s16 param_2) {
    if (p != 0) {
        fn_800632A8((u8*)p + 0x2200, -1);
        fn_8006058C((u8*)p + 0x1424, -1);
        if ((u8*)p + 0x1388 != 0) {
            fn_801E0D40((u8*)p + 0x13e4, (void*)&fn_80020304, 0x34, 1);
            fn_801E0D40((u8*)p + 0x1398, (void*)&fn_80020344, 0x2c, 1);
        }
        if (param_2 > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_80021220(void) {
    fn_8011526C();
}

extern "C" s32 fn_801153EC(s32, s32, s32);
extern "C" void fn_80021240(s32 a, s32 b, s32 c) {
    s32 z = c;
    s32 y = b;
    s32 x = a;
    switch (fn_801153EC(x, y, z)) {
    case 1:
        break;
    case 2:
        fn_80021240(x, y, z);
        break;
    }
}

extern "C" s32 fn_8002185C(void) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3440) & (1 << i)) {
            count++;
        }
    }
    return count;
}

extern "C" s32 fn_800218C4(void) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3444) & (1 << i)) {
            count++;
        }
    }
    return count;
}

extern "C" s32 fn_8002192C(void) {
    s32 count = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            count++;
        }
    }
    return count;
}

extern "C" s32 fn_80021994(void) {
    u8 mask = lbl_802BB0FC[0xee];
    u8 i;
    for (i = 0; i < 4; i++) {
        if ((u8)(mask & (1 << i))) {
            return i;
        }
    }
    return -1;
}

extern u8 lbl_802B7CA0[];
extern char* lbl_8020631C[];
extern char* lbl_80206200[];
extern char lbl_802FBCB4[4];
extern "C" void fn_801E6768(void*, char*);
extern "C" void fn_801E66C0(void*, char*);
extern "C" void fn_800219D8(u8* param_1, s32 param_2, void* param_3, s32 param_4) {
    char** table;
    if (param_4 == 0) {
        table = lbl_80206200;
    } else {
        table = lbl_8020631C;
    }
    if (param_1[param_2 * 0x4c + 0x1e8] >= 0x47) {
        fn_801E6768(param_3, lbl_802FBCB4);
    } else {
        fn_801E6768(param_3, table[param_1[param_2 * 0x4c + 0x1e8]]);
    }
    if (param_1[param_2 * 0x4c + 0x1e9] >= 0x47) {
        fn_801E66C0(param_3, lbl_802FBCB4);
    } else {
        fn_801E66C0(param_3, table[param_1[param_2 * 0x4c + 0x1e9]]);
    }
}

extern "C" void fn_80021A98(void* param_1, u8* param_2, char* param_3, s32 param_4) {
    char** table = param_4 == 0 ? lbl_80206200 : lbl_8020631C;
    param_3[0] = 0;
    if (param_2[0] >= 0x47) {
        fn_801E6768(param_3, lbl_802FBCB4);
    } else {
        fn_801E6768(param_3, table[param_2[0]]);
    }
    if (param_2[1] >= 0x47) {
        fn_801E66C0(param_3, lbl_802FBCB4);
    } else {
        fn_801E66C0(param_3, table[param_2[1]]);
    }
}

extern "C" void fn_80021B4C(void* param_1, char* param_2, u16* param_3, s32 param_4) {
    s32 j;
    char** p;
    char cVar3;
    s32 i;
    char** table;
    table = param_4 == 0 ? lbl_80206200 : lbl_8020631C;
    for (i = 0; i < 2; i++) {
        p = table;
        cVar3 = 0;
        for (j = 0; j < 0x47; j++) {
            if (*(u16*)*p == *param_3) {
                break;
            }
            p++;
            cVar3++;
        }
        *param_2 = cVar3;
        param_3++;
        param_2++;
    }
}

extern char* lbl_80206450[];
extern "C" s32 fn_80021C00(void* param_1, u16 param_2, s32 param_3);
extern "C" void fn_80021BB8(void* param_1, u16 param_2, void* param_3, s32 param_4) {
    s32 index = fn_80021C00(param_1, param_2, param_4);
    fn_801E6768(param_3, lbl_80206450[index]);
}

extern "C" s32 fn_80021C00(void* param_1, u16 param_2, s32 param_3) {
    u16 uVar1;
    uVar1 = param_2;
    if (uVar1 < 2000) {
        return 0;
    }
    if (uVar1 < 3000) {
        return 1;
    }
    if (uVar1 < 4000) {
        return 2;
    }
    if (uVar1 < 6000) {
        return 3;
    }
    if (uVar1 < 8000) {
        return 4;
    }
    if (uVar1 < 10000) {
        return 5;
    }
    return 6;
}

extern u8 lbl_802BB0FC[];
extern char* lbl_8020631C[];
extern char* lbl_80206200[];
extern char lbl_802FBCB4[];
extern "C" void fn_801E6768(void*, char*);
extern "C" void fn_801E66C0(void*, char*);
extern "C" s32 fn_80021C6C(u8* param_1, u8 param_2) {
    s32 count = 0;
    s32 n = *(s32*)(param_1 + 0x3f0);
    u8 mask = lbl_802BB0FC[0xee];
    s32 i;
    for (i = 0; i < n; i++) {
        u8 uVar3 = param_1[0x470 + i] & 0xf;
        if (uVar3 == 4) {
            u8 uVar2;
            s32 r;
            for (uVar2 = 0; uVar2 < 4; uVar2++) {
                if ((u8)(mask & (1 << uVar2)) != 0) {
                    r = uVar2;
                    goto found;
                }
            }
            r = -1;
found:
            uVar3 = r;
        }
        if (uVar3 == param_2) {
            count++;
        }
    }
    return count;
}

extern "C" s32 fn_80021D04(void) {
    s32 i;
    u32 mask = *(u32*)(lbl_802B7CA0 + 0x3444);
    for (i = 3; i >= 0; i--) {
        if (mask & (1 << i)) {
            return i;
        }
    }
    return -1;
}

extern "C" u8 fn_80021D5C(void) {
    u8 ret = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3444) & (1 << i)) {
            ret = (u8)((u8)ret | (1 << i));
        }
    }
    return ret;
}

extern "C" s32 fn_80021DDC(s32 param_1) {
    return *(s32*)(lbl_802BB0FC + param_1 * 0x4c + 0x1b0) + *(s32*)(lbl_802BB0FC + param_1 * 0x4c + 0x1a8) +
           *(s32*)(lbl_802BB0FC + param_1 * 0x4c + 0x1c8) + *(s32*)(lbl_802BB0FC + param_1 * 0x4c + 0x1cc) +
           *(s32*)(lbl_802BB0FC + param_1 * 0x4c + 0x1ac);
}

extern "C" s32 fn_80021E14(s32 rank) {
    s32 players[4][2];
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        u32 mask = *(u32*)(lbl_802B7CA0 + 0x3440);
        if (mask & (1 << i)) {
            u8* p = lbl_802BB0FC + i * 0x4c;
            players[count][0] = i;
            players[count][1] = *(s32*)(p + 0x1ac) + *(s32*)(p + 0x1a8) + *(s32*)(p + 0x1b0) + *(s32*)(p + 0x1c8) + *(s32*)(p + 0x1cc);
            count++;
        }
    }
    if (count > 0) {
        for (s32 end = count - 1; end > 0; end--) {
            for (s32 j = 0; j < end; j++) {
                if (players[j][1] < players[j + 1][1]) {
                    s32 tmp = players[j][0];
                    players[j][0] = players[j + 1][0];
                    players[j + 1][0] = tmp;
                    tmp = players[j][1];
                    players[j][1] = players[j + 1][1];
                    players[j + 1][1] = tmp;
                }
            }
        }
        if (rank >= count) {
            rank = count - 1;
        }
        return players[rank][0];
    }
    return 0;
}

extern "C" s32 fn_80021F70(s32 rank) {
    s32 players[4][2];
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (*(u32*)(lbl_802B7CA0 + 0x3448) & (1 << i)) {
            u8* p = lbl_802BB0FC + i * 0x4c;
            players[count][0] = i;
            players[count][1] = *(s32*)(p + 0x1ac) + *(s32*)(p + 0x1a8) + *(s32*)(p + 0x1b0) +
                                *(s32*)(p + 0x1c8) + *(s32*)(p + 0x1cc);
            count++;
        }
    }
    if (count > 0) {
        for (s32 end = count - 1; end > 0; end--) {
            for (s32 j = 0; j < end; j++) {
                if (players[j][1] < players[j + 1][1]) {
                    s32 tmp = players[j][0];
                    players[j][0] = players[j + 1][0];
                    players[j + 1][0] = tmp;
                    tmp = players[j][1];
                    players[j][1] = players[j + 1][1];
                    players[j + 1][1] = tmp;
                }
            }
        }
        if (rank >= count) rank = count - 1;
        return players[rank][0];
    }
    return 0;
}

extern "C" s32 fn_800220CC(s32 player, int ties)
{
    s32 players[4][2];
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        u32 mask = *(u32*)(lbl_802B7CA0 + 0x3440);
        if (mask & (1 << i)) {
            players[count][0] = i;
            players[count][1] = fn_80021DDC(i);
            count++;
        }
    }
    if (count > 0) {
        for (s32 end = count - 1; end > 0; end--) {
            for (s32 j = 0; j < end; j++) {
                if (players[j][1] < players[j+1][1]) {
                    s32 tmp = players[j][0];
                    players[j][0] = players[j+1][0];
                    players[j+1][0] = tmp;
                    tmp = players[j][1];
                    players[j][1] = players[j+1][1];
                    players[j+1][1] = tmp;
                }
            }
        }
        s32 rank = 0;
        for (s32 i = 0; i < count; i++) {
            if (ties) {
                if (i && players[i][1] != players[i-1][1]) rank = i;
                if (player == players[i][0]) return rank;
            } else if (player == players[i][0]) {
                return i;
            }
        }
    }
    return 0;
}

extern "C" s32 fn_80022280(s32 player, int ties)
{
    s32 players[4][2];
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        if ((1 << i) & *(u32*)(lbl_802B7CA0 + 0x3448)) {
            players[count][0] = i;
            players[count][1] = fn_80021DDC(i);
            count++;
        }
    }
    if (count > 0) {
        for (s32 end = count - 1; end > 0; end--) {
            for (s32 j = 0; j < end; j++) {
                if (players[j][1] < players[j+1][1]) {
                    s32 tmp = players[j][0];
                    players[j][0] = players[j+1][0];
                    players[j+1][0] = tmp;
                    tmp = players[j][1];
                    players[j][1] = players[j+1][1];
                    players[j+1][1] = tmp;
                }
            }
        }
        s32 rank = 0;
        for (s32 i = 0; i < count; i++) {
            if (ties) {
                if (i && players[i][1] != players[i-1][1]) rank = i;
                if (player == players[i][0]) return rank;
            } else if (player == players[i][0]) {
                return i;
            }
        }
    }
    return 0;
}

extern "C" void fn_80022434(void) {}

extern "C" BOOL dNpc_setAnm(void* p, void* a, void* b, void* c, f32 f1, f32 f2, f32 f3, f32 f4) {
    BOOL ret = FALSE;
    if (p != 0) {
        fn_80010A58(p, fn_800638A4(a, b, lbl_802B7CA0 + 0x2200, 0x40), c, f1, f2, f3, f4);
        ret = TRUE;
    }
    return ret;
}

#include "Navi/d_particle.h"
// Starts the three particles 0x2D to 0x2F, which make up one effect, at `pos`. `scale` points to their
// scale (three floats), or is 0 for the default.
extern "C" void dNavi_setParticles2Dto2F(void* pos, s32 scale) {
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 0x2d, pos, 0, (void*)scale, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
    }
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 0x2e, pos, 0, (void*)scale, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
    }
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 0x2f, pos, 0, (void*)scale, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
    }
}

// Starts the four particles 0 to 3, which make up one effect, at `pos`. `scale` points to their
// scale (three floats), or is 0 for the default.
extern "C" void dNavi_setParticles00to03(void* pos, s32 scale) {
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 0, pos, 0, (void*)scale, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
    }
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 1, pos, 0, (void*)scale, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
    }
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 2, pos, 0, (void*)scale, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
    }
    if (g_dPa_control != 0) {
        dPa_control_set(g_dPa_control, 8, 3, pos, 0, (void*)scale, NAVI_PA_ALPHA_OPAQUE, 0, 0, 0, 0);
    }
}

