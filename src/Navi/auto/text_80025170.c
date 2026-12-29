#include "types.h"
#include "Navi/gba_link.h"
#include "Navi/d_naviMap.h"
#include "Navi/f_op_actor.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80025170-0x800275d8 (75 functions). split_file divides it into the game's real files.

extern u8 lbl_802FED9C;
extern u8 lbl_802FED9D;
extern u8 lbl_802FED9E;
extern u8 lbl_802FED9F;
extern u8 lbl_802FEDA4;
extern u8 g_mDoCPd_cpadInfo[];
extern "C" void fn_801E0D40(void*, void*, s32, s32);
extern "C" void fn_800251D8(u8* p);
extern "C" void* fn_80026E54(void*, s16);
extern "C" u8 lbl_802BBD38[];
struct NaviEntry { u8 pad[0x1c]; int flag; };
struct NaviSlot { NaviEntry e[16]; s16 cur; s16 next; };
struct NaviEnt14 { int a[3]; int val; int b; };
struct NaviSlot2C { NaviEnt14 e[2]; s16 cur; s16 next; };
struct NaviEnt18 { int a[5]; int val; };
struct NaviEnt1C { int a[7]; };
struct NaviEnt0C { int a, b; u8 flag; };
struct NaviSlot21C { int values[108]; u8 flags[108]; };
extern NaviEnt0C lbl_802BC6C8[4][108];
extern NaviSlot21C lbl_802BDB08[4];
extern s16 lbl_802FEDA8[4];
extern s16 lbl_802FEDB0[4];
struct StateObj_800274C8;
typedef BOOL (StateObj_800274C8::*StateFunc_800274C8)(int);
struct StateObj_800274C8 {
    u8 pad[0x51];
    u8 m_51, m_52, m_53, m_54, m_55;
    u8 pad56[0xac - 0x56];
    StateFunc_800274C8 m_funcAC;
    StateFunc_800274C8 m_func;
    u8 pad2[4];
    s16 m_unk[4];
    s8 pad3;
    s8 m_state;
};
struct NaviSlot34 { NaviEnt18 e[2]; s16 cur; s16 next; };
extern u8 lbl_802BC618[];
extern u8 lbl_802BBD28[];
struct NaviComPacket {
    u8 input3Lo : 2;
    u8 input2Hi : 6;
    u8 input2Lo : 4;
    u8 input1Hi : 4;
    u8 input1Lo : 6;
    u8 input0Hi : 2;
    u8 input0Lo;
    u16 data : 12;
    u16 state : 4;
    u8 sequence;
    u8 input3Hi;
    u32 payload[2];
    u32 checksum;
};
extern u8 lbl_802BC548[];
extern u8 lbl_802BE378[];
extern char lbl_802FBDB8[6];
extern u8 lbl_802FBDC0;
extern u8 lbl_802FBDC8;
extern "C" void fn_80021240(void*, void*, void*);
extern "C" void fn_800274C8(void*);
extern u8 lbl_802B7CA0[];
extern u32 lbl_80226340[];
extern u8 lbl_80226364[];
extern u8 lbl_80226374[];
extern u8 lbl_80226394[];
extern u32 lbl_802262BC[];
extern u8 g_mDoHIO_root[];
extern u8 lbl_802A354C[];
extern u32 g_NaviComReady;
extern "C" void fn_801E41AC(void* dst, void* src, ...);
extern "C" u32 fn_800137B8(void*, s32, s32);
extern "C" void JKRHeap_free(void*, s32);
extern "C" void fn_800252B4(u8*);
extern "C" u8 mDoHIO_createChild(void*, void*, void*);
extern "C" void fn_80021220(void*, s32);

extern "C" void fn_8015AB1C(void*);
extern "C" int fn_800254CC(u8* param_1);
extern "C" void* fn_80025170(u8* p, s16 n) {
    if (p != 0) {
        fn_800251D8(p);
        fn_801E0D40(p + 0x40, (void*)fn_80026E54, 0xd4, 4);
        if (n > 0) {
            fn_8015AB1C(p);
        }
    }
    return p;
}

extern "C" void fn_800251D8(u8* param_1) {
    u8* p = param_1;
    s32 i = 0;
    do {
        JKRHeap_free(*(void**)(p + 0x394), 0);
        *(u32*)(p + 0x394) = 0;
        i++;
        *(u32*)(p + 0x3c4) = 0;
        p += 4;
    } while (i < 0xc);
    fn_80021220(param_1, 0);
    fn_80021220(param_1 + 8, 0);
    g_NaviComReady = 0;
}

extern "C" void fn_80025268(u8* p) {
    fn_800252B4(p);
    lbl_802A354C[4] = mDoHIO_createChild(g_mDoHIO_root + 4, lbl_80226364, lbl_802A354C);
}

extern u8 lbl_802FEDA0, lbl_802FEDA1, lbl_802FEDB8, lbl_802FEDBC[4], lbl_802FEDC0, lbl_802FEDC1;
extern u32 lbl_802FED88, lbl_802FED8C, lbl_802FED90, lbl_802FED98;
extern u8 lbl_802FFD08[4];
extern "C" void fn_80026E90(u8*, u8, int);
extern "C" void fn_800262B8(u8);
extern "C" void fn_800267BC(u8);
extern "C" void fn_80026BD8(u8);
extern "C" void fn_80025FC0(u8);
extern "C" void fn_8002611C(u8);
#pragma use_lmw_stmw off
extern "C" void fn_800252B4(u8* p) {
    extern u32 lbl_802026C0[3];
    extern u8 lbl_802BB918[];
    if ((int)g_NaviComReady == 1) return;
    *(StateFunc_800274C8*)(p + 0x3f4) = *(StateFunc_800274C8*)lbl_802026C0;
    for (u8 i = 0; i < 4; i++) {
        fn_80026E90(p + (0x40 + i * 0xd4), i, 1);
        (&lbl_802FEDA4)[i] = 0;
        ((u32*)(lbl_802BB918 + 0x410))[i] = 0;
        fn_800262B8(i);
        fn_800267BC(i);
        fn_80026BD8(i);
        fn_80025FC0(i);
        (&lbl_802FEDB8)[i] = 0;
        fn_8002611C(i);
        lbl_802FEDBC[i] = 0;
        for (s16 j = 0; j < 8; j++)
            ((u16 (*)[8])(lbl_802BB918 + 0x3290))[i][j] = 0;
        ((u32*)(lbl_802BB918 + 0x3270))[i] = 0;
        ((u32*)(lbl_802BB918 + 0x3280))[i] = 0;
    }
    lbl_802FED9C = 0;
    lbl_802FED9D = 0;
    lbl_802FED9E = 0;
    lbl_802FED9F = 0;
    lbl_802FEDA0 = 0;
    lbl_802FEDA1 = 0;
    lbl_802FED98 = 0;
    *(u32*)(p + 0x390) = 0;
    p[0x401] = 0;
    lbl_802FED88 = 0;
    lbl_802FED8C = 0;
    lbl_802FED90 = 0;
    lbl_802FEDC0 = 0;
    lbl_802FEDC1 = lbl_802FFD08[lbl_802FEDC0];
    g_NaviComReady = 1;
}
#pragma use_lmw_stmw reset
extern "C" void fn_8002544C(u8* param_1) {
    fn_800254CC(param_1);
}

extern "C" s32 fn_80025570(u8* param_1);
extern "C" void fn_8002546C(u8* param_1) {
    fn_80025570(param_1);
}

extern "C" int NaviCom_requestCourseFiles(u8* param_1);
extern "C" void fn_8002548C(u8* param_1) {
    NaviCom_requestCourseFiles(param_1);
}

// A DVD thread command that loads a file into memory (mDoDvdThd_toMainRam_c).
struct NaviLoadRequest {
    /* 0x00 */ u8 unk_0x00[0xc];
    /* 0x0C */ u8 ready;
    /* 0x10 */ virtual ~NaviLoadRequest();
    /* 0x14 */ u8 mountDirection;
    /* 0x18 */ s32 entryNumber;
    /* 0x1C */ void* data;
    /* 0x20 */ u32 size;
    /* 0x24 */ u32 heap;
};
extern "C" int NaviCom_waitCourseFiles(u8* p);
extern "C" void fn_800254AC(u8* p) {
    NaviCom_waitCourseFiles(p);
}

#pragma use_lmw_stmw off
extern "C" int fn_800254CC(u8* param_1) {
    u8 buf[0x100];
    u32* slot = (u32*)param_1;
    u32* table = lbl_802262BC;
    s32 i = 0;
    s32 v = *(s32*)(lbl_802B7CA0 + 0x343c) + 1;
    do {
        if (slot[4] == 0) {
            fn_801E41AC(buf, lbl_80226374, v, *table);
            slot[4] = fn_800137B8(buf, 0, 0);
        }
        i++;
        table++;
        slot++;
    } while (i < 3);
    return 2;
}

extern "C" u8 lbl_802FED9C;
extern "C" s32 fn_80025570(u8* param_1) {
    u8* a;
    u32* p;
    u8* q;
    s32 i;
    u32 zero;
    s32 c;

    a = *(u8**)(param_1 + 0x10);
    if (a != 0) {
        c = a[0xc];
        if (c == 0) {
            return 0;
        }
    }
    a = *(u8**)(param_1 + 0x14);
    if (a != 0) {
        c = a[0xc];
        if (c == 0) {
            return 0;
        }
    }
    q = param_1 + 8;
    a = *(u8**)(q + 0x10);
    if (a != 0) {
        c = a[0xc];
        if (c == 0) {
            return 0;
        }
    }
    i = 0;
    p = (u32*)param_1;
    zero = i;
    for (; i < 3; i++) {
        if (p[4] != 0) {
            p[0xe5] = ((u32*)p[4])[7];
            p[0xf1] = ((u32*)p[4])[8];
            if (p[4] != 0) {
                a = (u8*)p[4];
                (*(void (**)(void*, s32))(*(u32*)(a + 0x10) + 8))(a, 1);
            }
            p[4] = zero;
        }
        p++;
    }
    return 4;
}

#pragma use_lmw_stmw reset
extern "C" int NaviCom_requestCourseFiles(u8* param_1) {
    u8 buf[0x100];
    u8 r = lbl_802B7CA0[0x1419];
    s32 i = 3;
    u32* table = lbl_80226340;
    u32* slot = (u32*)(param_1 + 0xc);
    do {
        if (slot[4] == 0) {
            fn_801E41AC(buf, lbl_80226394, "RULE0", r, *table);
            slot[4] = fn_800137B8(buf, 0, 0);
        }
        i++;
        table++;
        slot++;
    } while (i < 0xc);
    return 2;
}

#pragma use_lmw_stmw off
// Phase function: waits until all the course's files are loaded, then keeps their data and size and deletes the
// load requests.
extern "C" int NaviCom_waitCourseFiles(u8* p) {
    NaviCom* self = (NaviCom*)p;
    for (int i = NAVI_COM_COURSE_FILE_FIRST; i < NAVI_COM_FILE_NUM; i++) {
        if (self->loadRequests[i] && (int)((NaviLoadRequest*)self->loadRequests[i])->ready == 0) {
            return NAVI_PHASE_INIT;
        }
    }
    for (int i = NAVI_COM_COURSE_FILE_FIRST; i < NAVI_COM_FILE_NUM; i++) {
        if (self->loadRequests[i]) {
            self->files[i] = ((NaviLoadRequest*)self->loadRequests[i])->data;
            self->fileSizes[i] = ((NaviLoadRequest*)self->loadRequests[i])->size;
            delete (NaviLoadRequest*)self->loadRequests[i];
            self->loadRequests[i] = 0;
        }
    }
    return NAVI_PHASE_COMPLETE;
}
#pragma use_lmw_stmw reset

#pragma use_lmw_stmw reset
extern "C" void fn_80025824(void* p) {
    fn_80021240(p, &lbl_802FBDC0, p);
}

extern "C" void fn_8002584C(u8* p) {
    fn_80021240(p + 8, &lbl_802FBDC8, p);
}

extern "C" void fn_80025878(u8* p) {
    for (u8 i = 0; i < 4; i++) {
        fn_800274C8(p + i * 0xd4 + 0x40);
    }
}

extern "C" int fn_800264AC(u8);
extern "C" void fn_800263B4(NaviEnt1C*, u8);
extern "C" void fn_800264D4(u8);
extern "C" void fn_80026448(u8);
extern "C" u16 fn_80026248(u8);
extern "C" void fn_80015870(u8*);
extern "C" BOOL NaviGbaCom_runActive(NaviGbaCom*, int);
#pragma optimization_level 4
extern "C" void fn_800258D4(u8* p) {
    extern void NaviPad_setGbaButtons(u8, int);
    extern u8 lbl_802BB0FC[], lbl_802BB918[];
    u8* base = lbl_802BB918;
    if ((s32)g_NaviComReady == 1) {
        volatile u8 i;
        for (i = 0; i < 4; i++) {
            int offset = i * 0xd4 + 0x40;
            fn_80015870(p + offset);
        }
        u8* events = base + 0xdb0;
        u8* flags = base + 0x21f0;
        u32* current = (u32*)(base + 0x3270);
        u32* previous = (u32*)(base + 0x3280);
        for (i = 0; i < 4; i++) {
            if ((u32)fn_800264AC(i)) {
                NaviEnt1C packet, tmp;
                fn_800263B4(&tmp, i);
                packet = tmp;
                fn_800264D4(i);
                fn_80026448(i);
                u8* bytes = (u8*)&packet;
                NaviPad_setGbaButtons(i, (u16)(bytes[3] | ((bytes[2] & 3) << 8)));
                *(u16*)(lbl_802BB0FC + i * 0x4c + 0x1a4) = *(u16*)(bytes + 6);
                *(u16*)(lbl_802BB0FC + i * 0x4c + 0x1a6) = *(u16*)(bytes + 4);
                *(int*)(lbl_802BB0FC + i * 0x14 + 0x84) = packet.a[2];
                *(int*)(lbl_802BB0FC + i * 0x14 + 0x88) = packet.a[3];
                *(int*)(lbl_802BB0FC + i * 0x14 + 0x8c) = packet.a[4];
                *(int*)(lbl_802BB0FC + i * 0x14 + 0x90) = packet.a[5];
                *(int*)(lbl_802BB0FC + i * 0x14 + 0x94) = packet.a[6];
            }
            *(u16*)(lbl_802BB0FC + i * 2 + 0xe4) = fn_80026248(i);
            lbl_802BB0FC[i * 0x4c + 0x1ed] = lbl_802FEDBC[i];
            previous[i] = current[i];
            for (int entry = 0, word = 0, j = 0; j < 108; entry += 12, word += 4, j++) {
                if (*(int*)(events + (i * 0x510 + entry)) == 1)
                    *(int*)(events + (i * 0x510 + entry)) = 0;
                if (flags[i * 0x21c + j + 0x1b0]) {
                    flags[i * 0x21c + j + 0x1b0] = 0;
                    *(int*)(lbl_802BB0FC + i * 4 + 0xd4) = *(int*)(flags + (i * 0x21c + word));
                }
            }
        }
        u8* channel = p + 0x40;
        for (i = 0; i < 4; i++, channel += 0xd4)
            NaviGbaCom_runActive((NaviGbaCom*)channel, (int)(p + 0x390));
    }
}
#pragma optimization_level reset
#pragma opt_propagation reset
extern "C" s32 fn_80025DE4(void);
extern "C" void NaviPad_setGbaButtons(u8, int);
extern u8 lbl_802BB0FC[];
// Updates which players' GBAs have an active link, here and in the play info. The buttons of the others are released.
extern "C" void NaviCom_updateActivePlayers(NaviCom* self) {
    fn_80025DE4();
    if ((s32)g_NaviComReady == 1) {
        for (volatile u8 i = 0; i < NAVI_COM_GBA_NUM; i++) {
            int active;
            if (!self->gba[i].enabled) active = false;
            else if (!self->gba[i].started) active = false;
            else if (self->gba[i].stopped == 1) active = false;
            else active = (u8)(self->gba[i].phase == NAVI_GBA_PHASE_ACTIVE);
            if (active) {
                self->gba[i].unk_0xAB = 1;
                self->activeMask |= 1 << i;
            } else {
                self->activeMask &= ~(1 << i);
                NaviPad_setGbaButtons(i, 0);
            }
        }
        ((NaviPlayInfo*)lbl_802BB0FC)->connectedPlayerMask = self->activeMask;
    }
}

extern "C" BOOL fn_80025D0C(u8* p1) {
    s32 i;
    s32 r;

    i = 0;
    while (i < 2) {
        if (p1[0x91] == 0) {
            r = 0;
        } else if (p1[0x92] == 0) {
            r = 0;
        } else if (p1[0x95] == 1) {
            r = 0;
        } else {
            r = p1[0x93] == 3;
        }
        if (r != 0) {
            return 0;
        }
        if (p1[0x165] == 0) {
            r = 0;
        } else if (p1[0x166] == 0) {
            r = 0;
        } else if (p1[0x169] == 1) {
            r = 0;
        } else {
            r = p1[0x167] == 3;
        }
        if (r != 0) {
            return 0;
        }
        p1 += 0x1a8;
        i++;
    }
    return 1;
}

extern "C" s32 fn_80025DE4(void) {
    s32 r = 0;
    s32 i;
    s8* p = (s8*)g_mDoCPd_cpadInfo;
    for (i = 0; i < 4; i++) {
        if (p[0x48] == 0) {
            r |= 1 << i;
        }
        p += 0x50;
    }
    return r;
}

struct NaviQueueState {
    u8 pad[0x420];
    NaviSlot slots[4];
    u8 padC30[0x180];
    NaviEnt0C entries[4][108];
    NaviSlot21C commands[4];
    u8 pad2A60[0x810];
    int values[4];
    u8 pad3280[0x10];
    u16 ids[4][8];
};
extern u8 lbl_802BB918[];
extern u8 lbl_802FEDBC[4];
extern "C" void fn_800261D4(u8, u16);
#pragma use_lmw_stmw off
extern "C" void fn_80025E60(u8 i) {
    NaviQueueState* base = (NaviQueueState*)lbl_802BB918;
    NaviSlot* slots = base->slots;
    NaviSlot* slot = slots + i;
    u16 id = *(u16*)((u8*)slot + slot->next * 32);
    u32 cmd = *(u32*)(slot->e[slot->next].pad + 8);
    int value = *(int*)(slot->e[slot->next].pad + 12);
    if (id > 0x600 && id <= 0x608U) base->ids[i][id - 0x601U] = id;
    lbl_802FEDBC[i] = ((u32)((u8*)slot)[slot->next * 32 + 2] >> 2) & 63;
    fn_800261D4(i, *(u16*)slot->e[slot->next].pad);
    u32 type = cmd >> 16;
    if (type == 15) base->values[i] = value;
    if (type == 1 || type == 10) {
        NaviEnt0C (*entries)[108];
        s16 index = (cmd & 15) + (s16)((cmd >> 4) & 15) * 10;
        if (type == 1) {
            entries = base->entries;
            entries[i][index].a = 1;
            entries[i][index].b = value;
            entries[i][index].flag = cmd >> 8;
        } else if (type == 10) {
            NaviSlot21C* commands = base->commands;
            commands[i].flags[index] = 1;
            commands[i].values[index] = cmd;
        }
    }
}
#pragma use_lmw_stmw reset

extern "C" void fn_80025FC0(u8 player) {
    NaviEnt0C* entries = lbl_802BC6C8[player];
    NaviSlot21C* slot = &lbl_802BDB08[player];
    lbl_802FEDA8[player] = -10;
    lbl_802FEDB0[player] = -1;
    for (int i = 0; i < 108; ++i) {
        entries[i].a = 0;
        slot->flags[i] = 0;
        entries[i].b = 0;
        entries[i].flag = 0;
        slot->values[i] = 0;
    }
}

extern "C" void fn_8002611C(u8 i) {
    u8* p = lbl_802BE378 + i * 0x204;
    u16* w;
    s32 n = 8;
    p[0x202] = 0;
    p[0x203] = 0;
    *(s16*)(p + 0x200) = 0;
    w = (u16*)p;
    do {
        w[0] = 0;
        w[1] = 0;
        w[2] = 0;
        w[3] = 0;
        w[4] = 0;
        w[5] = 0;
        w[6] = 0;
        w[7] = 0;
        w[8] = 0;
        w[9] = 0;
        w[10] = 0;
        w[11] = 0;
        w[12] = 0;
        w[13] = 0;
        w[14] = 0;
        w[15] = 0;
        w[16] = 0;
        w[17] = 0;
        w[18] = 0;
        w[19] = 0;
        w[20] = 0;
        w[21] = 0;
        w[22] = 0;
        w[23] = 0;
        w[24] = 0;
        w[25] = 0;
        w[26] = 0;
        w[27] = 0;
        w[28] = 0;
        w[29] = 0;
        w[30] = 0;
        w[31] = 0;
        w += 0x20;
    } while (--n != 0);
}

extern "C" void fn_800261D4(u8 i, u16 param_2) {
    u8* p;
    u8* c;
    if (param_2 != 0) {
        p = lbl_802BE378 + i * 0x204;
        if (param_2 != *(u16*)(p + 0x200)) {
            u8 n = p[0x203];
            c = p + 0x203;
            if (*(u16*)(p + n * 2) == 0) {
                *(u16*)(p + n * 2) = param_2;
                (*c)++;
            }
        } else {
            param_2 = 0;
        }
    }
    p = lbl_802BE378;
    p += i * 0x204;
    *(u16*)(p + 0x200) = param_2;
}

extern "C" u16 fn_80026248(u8 i) {
    u8* c;
    u8* p = lbl_802BE378 + i * 0x204;
    u8 n = p[0x202];
    u16 value = *(u16*)(p + n * 2);
    if (value == 0) {
        return value;
    }
    *(u16*)(p + n * 2) = 0;
    c = p + 0x202;
    (*c)++;
    return value;
}

extern "C" void fn_8002628C(u8 i, s32 j, u32 v) {
    u8* p = lbl_802BBD38 + i * 0x204;
    *(u32*)(p + *(s16*)(p + 0x202) * 0x20 + j * 4) = v;
}

extern "C" void fn_800262B8(u8 i) {
    u8* p = lbl_802BBD38 + i * 0x204;
    u32* w = (u32*)p;
    s32 n = 2;
    do {
        w[0] = 0; w[1] = 0; w[2] = 0; w[3] = 0; w[4] = 0; w[7] = 0;
        w[8] = 0; w[9] = 0; w[10] = 0; w[11] = 0; w[12] = 0; w[15] = 0;
        w[16] = 0; w[17] = 0; w[18] = 0; w[19] = 0; w[20] = 0; w[23] = 0;
        w[24] = 0; w[25] = 0; w[26] = 0; w[27] = 0; w[28] = 0; w[31] = 0;
        w[32] = 0; w[33] = 0; w[34] = 0; w[35] = 0; w[36] = 0; w[39] = 0;
        w[40] = 0; w[41] = 0; w[42] = 0; w[43] = 0; w[44] = 0; w[47] = 0;
        w[48] = 0; w[49] = 0; w[50] = 0; w[51] = 0; w[52] = 0; w[55] = 0;
        w[56] = 0; w[57] = 0; w[58] = 0; w[59] = 0; w[60] = 0; w[63] = 0;
        w += 0x40;
    } while (--n != 0);
    *(s16*)(p + 0x200) = 0;
    *(s16*)(p + 0x202) = 0;
}

extern "C" void fn_800263B4(NaviEnt1C* dst, u8 i) {
    u8* p = lbl_802BBD38 + i * 0x204;
    *dst = *(NaviEnt1C*)(p + *(s16*)(p + 0x200) * 0x20);
}

extern "C" void fn_80026410(u8 i) {
    u8* p = lbl_802BBD38 + i * 0x204;
    (*(s16*)(p + 0x202))++;
    if (*(s16*)(p + 0x202) >= 0x10) {
        *(s16*)(p + 0x202) = 0;
    }
}

extern "C" void fn_80026448(u8 i) {
    u8* p = lbl_802BBD38 + i * 0x204;
    (*(s16*)(p + 0x200))++;
    if (*(s16*)(p + 0x200) >= 0x10) {
        *(s16*)(p + 0x200) = 0;
    }
}

extern "C" void fn_80026480(u8 i) {
    NaviSlot* s = (NaviSlot*)lbl_802BBD38 + i;
    s->e[s->next].flag = 1;
}

extern "C" u8 lbl_802BBD38[];
extern "C" int fn_800264AC(u8 i) {
    u8* p = lbl_802BBD38 + i * 0x204;
    p += *(s16*)(p + 0x200) * 0x20;
    return *(int*)(p + 0x1c);
}

extern "C" void fn_800264D4(u8 i) {
    NaviSlot* s = (NaviSlot*)lbl_802BBD38 + i;
    s->e[s->cur].flag = 0;
}

extern u8 lbl_802BBD38[];
extern "C" u8 fn_800265AC(u8);
extern "C" void fn_80026500(u8 param_1) {
    lbl_802FED9C |= (u8)(1 << param_1);
}

extern u8 lbl_802FED9C;
extern "C" void fn_80026520(void) {
    lbl_802FED9C = 0;
}

extern "C" int fn_8002652C(void) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (fn_800265AC(i)) {
            u8 m = lbl_802FED9C & (u8)(1 << i);
            if (!m) {
                return 0;
            }
        }
    }
    return 1;
}

extern "C" u8 fn_800265AC(u8 i) {
    u8 v = *(volatile u8*)&lbl_802FED9D;
    return (u8)(v & (u8)(1 << i));
}

extern "C" void fn_800265D0(u8 param_1) {
    lbl_802FED9D |= (u8)(1 << param_1);
}

extern "C" void fn_800265F0(u8 param_1) {
    lbl_802FED9D &= ~((u8)(1 << param_1));
}

extern "C" void fn_80026610(u8 param_1) {
    lbl_802FED9E |= (u8)(1 << param_1);
}

extern u8 lbl_802FED9E;
extern "C" void fn_80026630(void) {
    lbl_802FED9E = 0;
}

extern "C" u32 fn_8002663C(void) {
    u8 i;
    for (i = 0; i < 4; i++) {
        u8 mask = 1 << i;
        if ((u8)(*(volatile u8*)&lbl_802FED9D & mask) != 0 && (u8)(*(volatile u8*)&lbl_802FED9E & mask) == 0) {
            return 0;
        }
    }
    return 1;
}

extern "C" u8 fn_80026694(void) {
    return lbl_802FED9F;
}

extern "C" void fn_8002669C(void) {
    lbl_802FED9F = 1;
}

extern u8 lbl_802FED9F;
extern "C" void fn_800266A8(void) {
    lbl_802FED9F = 0;
}

extern u8 lbl_802FEDA4;
extern u8 lbl_802FED9D;
extern "C" void fn_800266B4(u8 param_1) {
    ((u8*)&lbl_802FEDA4)[param_1] = 1;
}

extern "C" void fn_800266C8(u8 param_1) {
    ((u8*)&lbl_802FEDA4)[param_1] = 2;
}

extern "C" u32 fn_800266DC(void) {
    volatile u32 result = 1;
    for (u8 i = 0; i < 4; i++) {
        if ((lbl_802FED9D & (1 << i)) != 0) {
            u8 val = ((u8*)&lbl_802FEDA4)[i];
            if (val == 2) {
                result = 2;
            }
            if (val == 0) {
                return 0;
            }
        }
    }
    return result;
}

extern "C" void fn_80026758(void) {
    lbl_802FEDA4 = 0;
    ((u8*)&lbl_802FEDA4)[1] = 0;
    ((u8*)&lbl_802FEDA4)[2] = 0;
    ((u8*)&lbl_802FEDA4)[3] = 0;
}

extern "C" void fn_80026774(void) {
    u32* p = (u32*)lbl_802BBD28;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
}

extern "C" int fn_80026790(u8 i, int j) {
    u8* p = lbl_802BC548 + i * 0x34;
    return *(int*)(p + *(s16*)(p + 0x30) * 0x18 + j * 4);
}

extern "C" void fn_800267BC(u8 i) {
    u32* w = (u32*)(i * 0x34 + lbl_802BC548);
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
    w[4] = 0;
    w[5] = 0;
    w[6] = 0;
    w[7] = 0;
    w[8] = 0;
    w[9] = 0;
    w[10] = 0;
    w[11] = 0;
    *(u16*)(w + 12) = 0;
    *(u16*)((u8*)w + 0x32) = 0;
}

extern "C" void fn_80026810(u8 i) {
    u8* p = lbl_802BC548 + i * 0x34;
    (*(s16*)(p + 0x30))++;
    if (*(s16*)(p + 0x30) >= 2) {
        *(s16*)(p + 0x30) = 0;
    }
}

extern "C" int fn_80026848(u8 i) {
    u8* p = lbl_802BC548 + i * 0x34;
    p += *(s16*)(p + 0x30) * 0x18;
    return *(int*)(p + 0x14);
}

extern "C" void fn_80026870(u8 i) {
    NaviSlot34* s = (NaviSlot34*)lbl_802BC548 + i;
    s->e[s->cur].val = 0;
}

extern "C" int fn_8002689C()
{
	return 0;
}

extern "C" int fn_800268A4()
{
	return 0;
}

extern "C" u8 fn_800275B8(u8*);
#pragma opt_loop_invariants off
extern "C" void fn_800268AC(void) {
    NaviComPacket msg;
    u32 input[4];
    u8 i;
    for (i = 0; i < 4; i++) {
        if ((u8)(*(volatile u8*)&lbl_802FED9D & (u8)(1 << i))) input[i] = ((u32*)lbl_802BBD28)[i];
        else input[i] = 0;
    }
    msg.input0Lo = input[0];
    msg.input0Hi = input[0] >> 8;
    msg.input1Lo = input[1] & 63;
    msg.input1Hi = input[1] >> 6;
    msg.input2Lo = input[2];
    msg.input2Hi = input[2] >> 4;
    msg.input3Lo = input[3];
    msg.input3Hi = input[3] >> 2;
    msg.sequence = (*(volatile u8*)&lbl_802FEDA0);
    ++(*(volatile u8*)&lbl_802FEDA0);
    msg.state = (u8)*(u32*)(lbl_802B7CA0 + 0x3444);
    if (!fn_800275B8(&lbl_802FEDC1)) {
        ++lbl_802FEDC0;
        lbl_802FEDC0 &= 3;
        lbl_802FEDC1 = lbl_802FFD08[lbl_802FEDC0];
    }
    u32* packet = (u32*)&msg;
    u32 bits = (lbl_802FEDC0 & 3) << 10;
    u32* flags = (u32*)(lbl_802BB0FC + 0x4c);
    if (*flags & 1) {
        *flags &= ~1;
        msg.data = bits | (*(u32*)(lbl_802BB0FC + 0xf4) & 1023);
    } else {
        msg.data = bits;
    }
    if (*flags & 2) {
        *flags &= ~2;
        packet[2] = *(u32*)(lbl_802BB0FC + 0x7c);
        packet[3] = *(u32*)(lbl_802BB0FC + 0x80);
    } else {
        packet[2] = packet[3] = 0;
    }
    packet[i] = packet[0] + packet[1] + packet[2] + packet[3];
    for (i = 0; i < 4; i++) {
        if ((u8)(*(volatile u8*)&lbl_802FED9D & (u8)(1 << i))) {
            u8* q = lbl_802BC548 + i * 0x34;
            *(u32*)(q + ((*(volatile s16*)(q + 0x32)) * 24 + 0)) = packet[0];
            *(u32*)(q + ((*(volatile s16*)(q + 0x32)) * 24 + 4)) = packet[1];
            *(u32*)(q + ((*(volatile s16*)(q + 0x32)) * 24 + 8)) = packet[2];
            *(u32*)(q + ((*(volatile s16*)(q + 0x32)) * 24 + 12)) = packet[3];
            *(u32*)(q + ((*(volatile s16*)(q + 0x32)) * 24 + 16)) = packet[4];
        }
    }
    for (i = 0; i < 4; i++) {
        if ((u8)(*(volatile u8*)&lbl_802FED9D & (u8)(1 << i))) {
            u8* q = lbl_802BC548 + i * 0x34;
            *(u32*)(q + ((*(volatile s16*)(q + 0x32)) * 24 + 20)) = 1;
            if (++(*(volatile s16*)(q + 0x32)) >= 2) (*(volatile s16*)(q + 0x32)) = 0;
        }
    }
}
#pragma opt_loop_invariants reset
extern "C" void fn_80026BD8(u8 idx) {
    u32* w = (u32*)(lbl_802BC618 + idx * 0x2c);
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
    w[4] = 0;
    w[5] = 0;
    w[6] = 0;
    w[7] = 0;
    w[8] = 0;
    w[9] = 0;
    *(u16*)(lbl_802BC618 + idx * 0x2c + 0x28) = 0;
    *(u16*)(lbl_802BC618 + idx * 0x2c + 0x2a) = 0;
}

extern "C" u32 fn_80015C28(u32 param);
#pragma use_lmw_stmw off
extern "C" void fn_80026C24(u8 i, u32* list, s32 n, u32 v) {
    u32* p = list;
    s32 rem = n;
    s32 sum = 0;
    for (; rem > 0; rem -= 4) {
        sum += fn_80015C28(*p);
        p++;
    }
    NaviSlot2C* s = (NaviSlot2C*)lbl_802BC618 + i;
    s->e[s->next].a[0] = (int)list;
    s->e[s->next].a[1] = n;
    s->e[s->next].a[2] = sum;
    s->e[s->next].b = v;
    s->e[s->next].val = 1;
}
#pragma use_lmw_stmw reset
extern "C" NaviEnt14 fn_80026CF0(u8 i) {
    NaviSlot2C* s = (NaviSlot2C*)lbl_802BC618 + i;
    return s->e[s->cur];
}

extern "C" int fn_80026D3C(u8 i) {
    u8* p = lbl_802BC618 + i * 0x2c;
    p += *(s16*)(p + 0x28) * 0x14;
    return *(int*)(p + 0x10);
}

extern u8 lbl_802BC618[];
extern "C" void fn_80026D64(u8 i) {
    u8* p = lbl_802BC618 + i * 0x2c;
    (*(s16*)(p + 0x2a))++;
    if (*(s16*)(p + 0x2a) >= 2) {
        *(s16*)(p + 0x2a) = 0;
    }
}

extern "C" void fn_80026D9C(u8 i) {
    u8* p = lbl_802BC618 + i * 0x2c;
    (*(s16*)(p + 0x28))++;
    if (*(s16*)(p + 0x28) >= 2) {
        *(s16*)(p + 0x28) = 0;
    }
}

extern "C" int fn_80026DD4(u8 i) {
    u8* p = lbl_802BC618 + i * 0x2c;
    p += *(s16*)(p + 0x2a) * 0x14;
    return *(int*)(p + 0xc);
}

extern "C" int fn_80026DFC(u8 i) {
    u8* p = lbl_802BC618 + i * 0x2c;
    p += *(s16*)(p + 0x28) * 0x14;
    return *(int*)(p + 0xc);
}

extern "C" void fn_80026E24(u8 i) {
    NaviSlot2C* s = (NaviSlot2C*)lbl_802BC618 + i;
    s->e[s->cur].val = 0;
}

extern "C" void fn_80026E50(void) {}

extern "C" void* fn_80026E54(void* ptr, s16 param_2) {
    if (ptr != nullptr && param_2 > 0) {
        fn_8015AB1C(ptr);
    }
    return ptr;
}

extern "C" void fn_80013DA0(void);
extern "C" void fn_80026EC4(u8* p);
extern u32 lbl_802026C0[3];
extern "C" void fn_80026E90(u8* p, u8, int) {
    fn_80013DA0();
    fn_80026EC4(p);
}

extern "C" void fn_80026EC4(u8* p) {
    *(u32*)(p + 0xac) = lbl_802026C0[0];
    *(u32*)(p + 0xb0) = lbl_802026C0[1];
    *(u32*)(p + 0xb4) = lbl_802026C0[2];
    p[0xd0] = 0;
    *(u32*)(p + 0xb8) = lbl_802026C0[0];
    *(u32*)(p + 0xbc) = lbl_802026C0[1];
    *(u32*)(p + 0xc0) = lbl_802026C0[2];
    *(u32*)(p + 0xc4) = 0;
    p[0xd1] = 0;
    p[0xd2] = 0;
}

extern "C" BOOL NaviGbaCom_activeIdle(s8* p) {
    if (p[0xd0] == 0) {
        p[0xd0]++;
    }
    return TRUE;
}

extern NaviGbaComStateFunc NaviGbaCom_activeIdleFunc;
// Runs the state function of a player's GBA while its link is active, entering the idle state first if there is
// none yet. Returns what the state function returns, FALSE when the link isn't active.
extern "C" BOOL NaviGbaCom_runActive(NaviGbaCom* self, int arg) {
    BOOL active;
    if (!self->enabled) active = FALSE;
    else if (!self->started) active = FALSE;
    else if (self->stopped == 1) active = FALSE;
    else active = (u8)(self->phase == NAVI_GBA_PHASE_ACTIVE);
    if (active) {
        if (!self->activeState) {
            NaviGbaComStateFunc newState = NaviGbaCom_activeIdleFunc;
            if (self->activeState != newState) {
                if (self->activeState) {
                    self->activeStep = -1;
                    (self->*self->activeState)(0);
                }
                self->activeState = newState;
                self->activeStep = 0;
                (self->*self->activeState)(0);
            }
        }
        return (self->*self->activeState)(arg);
    }
    return FALSE;
}

extern "C" int fn_801E1070(void* p);
extern "C" int fn_801E10A0(void* p, void* f);
extern "C" void fn_801E10DC(void* self, s32 arg);
extern u8 lbl_802263C4[];
extern "C" void fn_800274C8(void* p) {
    StateObj_800274C8* self = (StateObj_800274C8*)p;
    if (fn_801E1070(&self->m_func) == 0) {
        StateFunc_800274C8 func = *(StateFunc_800274C8*)lbl_802263C4;
        if (fn_801E10A0(&self->m_func, &func) != 0) {
            if (fn_801E1070(&self->m_func) != 0) {
                self->m_state = -1;
                (self->*self->m_func)(0);
            }
            self->m_func = func;
            self->m_state = 0;
            self->m_unk[0] = 0;
            self->m_unk[1] = 0;
            self->m_unk[2] = 0;
            self->m_unk[3] = 0;
            (self->*self->m_func)(0);
        }
    }
    (self->*self->m_func)(0);
}

extern "C" u8 fn_800275B8(u8* param_1) {
    if (*(volatile u8*)param_1 != 0) {
        *param_1 = *param_1 - 1;
    }
    return *param_1;
}

