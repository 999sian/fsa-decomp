// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80030778-0x8003a014 (121 functions). split_file divides it into the game's real files.

extern "C" int fn_800294AC(int, int, int, int, int, int, int, float, unsigned char, unsigned char);
extern "C" int fn_8002A94C(int);
extern "C" int fn_800218C4(void*);
extern "C" void fn_80029208(const char*, ...);
extern "C" void fn_80032658(void*);
struct Event_80032698 { unsigned char type, unk1; short id; };
struct Pos_80032698 { short x, y; };
struct EventWord_80032698 { unsigned value; };
extern "C" void fn_80030B3C(void*);
extern "C" void fn_8002F228(int);
extern "C" void fn_8002E3C4(void*, int);
extern "C" void fn_8002A3CC(void*, void*, int, int);
extern char lbl_802BB0FC[];
extern char lbl_80245224[];
extern "C" unsigned int lbl_802FEDDC;
extern unsigned char lbl_802FEE44;
extern unsigned char lbl_802FEE43;
extern unsigned int lbl_802FEE30;
extern int lbl_802FEDE4;
extern float lbl_802FFD38;
extern float lbl_802FFD44;
extern char lbl_802BEF44[];
extern unsigned char lbl_802B7CA0[];
extern unsigned int lbl_802444F4[];
extern unsigned int lbl_80244524[];
extern "C" int fn_80039CB8(void* p, int x, int cnt, int n = 0);
extern char lbl_802BEE18[];
extern "C" void fn_80030250(int);
extern "C" void fn_800302F0(int);
extern "C" void fn_800300C0(int, float, int, int, int);
extern "C" void fn_8002F358(int, int);
extern "C" void fn_80033ADC(void*, void*);
extern float lbl_802FFD48;
extern int lbl_80244A88[];

extern "C" void fn_80030778(void* p) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x400) = *(unsigned char*)((char*)p + 0xc);
    *(unsigned int*)((char*)lbl_802BB0FC + 0x444) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x450) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x45c) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x468) &= 0xfffffff7;
    fn_80030250(2);
    fn_800302F0(3);
}

extern "C" void fn_800307E4(void* p) {
    fn_80030B3C(p);
}

extern "C" void fn_80030804(void* p) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x400) = *(unsigned char*)((char*)p + 0xc);
    *(unsigned int*)((char*)lbl_802BB0FC + 0x444) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x450) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x45c) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x468) &= 0xfffffff7;
    fn_80030250(2);
    fn_800302F0(3);
}

extern "C" void fn_80030870(void* p) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x400) = *(unsigned char*)((char*)p + 0xc);
    *(unsigned int*)((char*)lbl_802BB0FC + 0x444) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x450) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x45c) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x468) &= 0xfffffff7;
    fn_80030250(2);
    fn_800302F0(3);
    if (lbl_802FEDE4 == 2 || lbl_802FEDE4 == 3) {
        fn_800300C0(0x16, lbl_802FFD38, 0, 0, 0);
    }
}

extern "C" void fn_80030908(void* p) {
    *(int*)p = *(int*)((char*)lbl_802BB0FC + 0x58) + 500;
    *(unsigned int*)((char*)p + 0x8) |= 0x40000;
}

extern "C" void fn_8003092C(void* p) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0xf8) |= 0x8;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x3ec) = 0;
    *(int*)((char*)p + 0x20) = *(int*)((char*)lbl_802BB0FC + 0x58) + 60000;
    fn_8002F358(0x8a, 0);
    if (*(unsigned char*)((char*)p + 0x32) == 0) {
        *(unsigned int*)((char*)p + 0x8) |= 0x2000000;
    } else {
        fn_80030B3C(p);
    }
}

extern "C" void fn_800309B0(void* p) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x400) = *(unsigned char*)((char*)p + 0xc);
    *(unsigned int*)((char*)lbl_802BB0FC + 0x444) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x450) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x45c) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x468) &= 0xfffffff7;
    fn_80030250(2);
    fn_800302F0(3);
}

extern "C" void fn_80030A1C(void* p) {
    *(int*)p = *(int*)((char*)lbl_802BB0FC + 0x58) + 500;
    *(unsigned char*)((char*)p + 0x31) |= 0x1;
    *(int*)((char*)p + 0x24) = *(int*)((char*)lbl_802BB0FC + 0x58);
}

extern "C" void fn_80030A48(void* p) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x400) = *(unsigned char*)((char*)p + 0xc);
    *(unsigned int*)((char*)lbl_802BB0FC + 0x444) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x450) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x45c) &= 0xfffffff7;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x468) &= 0xfffffff7;
    fn_80030250(2);
    fn_800302F0(3);
}

extern "C" void fn_80030AB4(void* p) {
    *(int*)p = *(int*)((char*)lbl_802BB0FC + 0x58) + 500;
    *(unsigned char*)((char*)p + 0x31) |= 0x4;
    *(unsigned int*)((char*)p + 0x8) |= 0x20000000;
}

extern "C" void fn_80030AE4(void* p) {
    *(unsigned int*)((char*)p + 0x8) = 0;
    *(unsigned char*)((char*)p + 0xc) = 0;
    *(unsigned char*)((char*)p + 0xd) = 0;
    *(unsigned char*)((char*)p + 0x31) = 0;
    *(unsigned char*)((char*)p + 0x34) = 0;
}

extern "C" void fn_80030B00(void* p) {
    if (*(int*)((char*)lbl_802BB0FC + 0x420) != 0) {
        return;
    }
    if (*(unsigned int*)((char*)lbl_802BB0FC + 0x40) & 2) {
        return;
    }
    *(unsigned int*)((char*)lbl_802BB0FC + 0xf8) |= 0x100;
    *(unsigned int*)((char*)p + 0x8) |= 0x8000;
}

extern "C" int fn_8002185C();
extern "C" int fn_800220CC(unsigned char, int);
extern unsigned int lbl_802447D8[][4];
extern unsigned int lbl_802FC710;
extern "C" int fn_80031BB8(unsigned char *p, unsigned char player)
{
  if ((*((int *) (lbl_802BB0FC + 0x420))) != 1)
  {
    return 0;
  }
  int idx = player;
  int mask;
  if (p[0x34] & (1 << idx))
  {
    return 0;
  }
  if (p[0x32])
  {
    return 0;
  }
  int row = fn_8002185C();
  unsigned int seed = lbl_802FC710 = (lbl_802FC710 * 1664525) + 1013904223;
  if ((((seed & 0x7fff) * 100) >> 15) < lbl_802447D8[row][fn_800220CC(idx, 0)])
  {
    p[0x34] |= 1 << idx;
    return 1;
  }
  return 0;
}

extern "C" void fn_80031CBC(void* p) {
    *(void**)((char*)p + 0x38) = *(void**)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0x40) |= 0x80000000;
}

extern "C" void fn_80031CDC(void* p) {
    *(unsigned int*)((char*)p + 0x8) = 0;
    *(unsigned char*)((char*)p + 0xc) = 0;
    *(unsigned char*)((char*)p + 0xd) = 0;
    *(unsigned char*)((char*)p + 0x29) = 0;
    *(unsigned int*)((char*)p + 0x24) = 0;
}

extern "C" void fn_800320BC(void* p) {
    *(void**)((char*)p + 0x64) = *(void**)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0x6c) |= 0x80000000;
}

extern "C" void fn_800320DC(void* p) {
    *(unsigned int*)((char*)p + 0x8) = 0;
    *(unsigned char*)((char*)p + 0xc) = 0;
    *(unsigned char*)((char*)p + 0xd) = 0;
    *(unsigned char*)((char*)p + 0x25) = 0;
    *(unsigned int*)((char*)p + 0x20) = 0;
}

extern "C" unsigned char fn_80032438(void*);
extern "C" void fn_8002FF34(int, int, int, unsigned);
extern "C" int fn_80039BD4(int*, int, int);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800320F8(int* p, int manager) {
    extern char lbl_80244850[], lbl_80244860[], lbl_80230C9C[];
    extern float lbl_802FFD3C;
    extern unsigned lbl_802FC710;
    int index = *(int*)(lbl_802BB0FC + 0x420);
    if ((lbl_802FEDDC & 0x20) && !(p[2] & 1) && !(lbl_802FEDDC & 0x900350) && !fn_8002A94C(manager) && fn_800218C4(lbl_802BB0FC) > 0) {
        unsigned ready = 0;
        int total = 0;
        total += *(int*)(lbl_802BB0FC + 0x1a8);
        total += *(int*)(lbl_802BB0FC + 0x1f4);
        total += *(int*)(lbl_802BB0FC + 0x240);
        total += *(int*)(lbl_802BB0FC + 0x28c);
        if (total <= *(short*)(lbl_802BEF44 + 0x148)) ready = 1;
        if (ready && p[8] <= *(int*)(lbl_802BB0FC + 0x58)) {
            p[2] = 7;
            p[0] = 0x5aa320;
            p[7] = 6;
            if (lbl_802FEDDC & 0x200) {
                ((unsigned char*)p)[0x24] = 1;
                p[0] = *(int*)(lbl_802BB0FC + 0x58);
            } else {
                ((unsigned char*)p)[0x24] = 0;
                p[0] = *(int*)(lbl_802BB0FC + 0x58);
            }
            lbl_802FEDDC |= 0x800000;
            fn_80029208(lbl_80244850);
            ((unsigned char*)p)[0xd] = fn_80032438(p);
            int delay = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x144));
            p[8] = delay + *(int*)(lbl_802BB0FC + 0x58);
        }
    }
    if ((p[2] & 2) && fn_800294AC(manager, (int)(lbl_80230C9C + index * 0x38 + ((unsigned char*)p)[0x24] * 0x1c), 10, 0, (int)fn_800320BC, 2, 0, lbl_802FFD3C, 0, 1)) {
        p[2] &= ~2;
        *(int*)(lbl_802BB0FC + 0x3dc) = ((unsigned char*)p)[0xd];
        for (int i = 0; i < 6; ++i) {
            unsigned seed = lbl_802FC710 * 1664525 + 1013904223;
            lbl_802FC710 = seed;
            fn_8002FF34(manager, 2, i * 3, ((seed & 0x7fff) * 30) >> 15);
        }
    }
    if ((p[2] & 0x80000000) && p[0] <= *(int*)(lbl_802BB0FC + 0x58)) {
        p[2] &= 0x7fffffff;
        if (!p[7]) {
            p[2] &= ~1;
            p[2] &= ~4;
            lbl_802FEDDC &= ~0x800000;
            *(int*)(lbl_802BB0FC + 0x3dc) = -1;
            fn_80029208(lbl_80244860);
        } else {
            --p[7];
            p[2] |= 0x40000000;
        }
    }
    if ((p[2] & 0x40000000) && !(*(int*)(lbl_802BB0FC + 0x4c) & 2)) {
        fn_80039BD4((int*)(manager + 0x364), 2, ((unsigned char*)p)[0xd]);
        p[2] &= ~0x40000000;
        p[2] |= 0x80000000;
        p[0] = *(int*)(lbl_802BB0FC + 0x58) + 800;
    }
}
#pragma pop
extern "C" unsigned char fn_80032438(void* p) {
    
    extern unsigned char* lbl_80231794[];
    unsigned char* table = lbl_80231794[lbl_802B7CA0[0x1419]];
    int i;
    unsigned int count = 0;
    for (i = 0; i < 36; i++) {
        if (table[i]) count++;
    }
    unsigned int seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
    unsigned int pick = count * (seed & 0x7fff) >> 15;
    for (i = 0; i < 36; i++) {
        if (table[i]) {
            if (pick != 0) pick--;
            else break;
        }
    }
    if (i != 36) return i;
    return 14;
}

extern "C" void fn_80032658(void* p) {
    *(int*)((char*)p + 0x8c) = *(int*)((char*)lbl_802BB0FC + 0x58) + 500;
    *(unsigned int*)((char*)p + 0x94) |= 0xc0000000;
}

extern "C" void fn_8003267C(void* p) {
    *(unsigned int*)((char*)p + 0x8) = 0;
    *(unsigned char*)((char*)p + 0xc) = 0;
    *(unsigned char*)((char*)p + 0xd) = 0;
    *(unsigned char*)((char*)p + 0x25) = 0;
    *(unsigned int*)((char*)p + 0x20) = 0;
}

#pragma push
#pragma opt_propagation off
#pragma use_lmw_stmw off
extern "C" void fn_80032698(int* p, int manager) {
    extern char lbl_80230D7C[], lbl_80244870[], lbl_802448E0[], lbl_802448F8[];
    extern unsigned char lbl_802FEE3C;
    extern float lbl_802FFD3C;
    extern unsigned lbl_802FC710;
    int index = *(int*)(lbl_802BB0FC + 0x420);
    if (lbl_802FEDDC & 0x200) {
        p[2] = (p[2] & 0xFFFFFFFE);
    }
    if ((lbl_802FEDDC & 0x01000000) && !(p[2] & 1) && !(lbl_802FEDDC & 0x900350) && (fn_8002A94C(manager) == 0) && (fn_800218C4(lbl_802BB0FC) == 1)) {
        unsigned seed = lbl_802FC710 = (lbl_802FC710 * 0x19660D) + 0x3C6EF35F;
        if ((((seed & 0x7FFF) * 0x64) >> 0xFU) < *(short*)(lbl_802BEF44 + 0x154)) {
            p[2] = 7;
            p[0] = 0x5AA320;
            p[7] = 6;
            if (lbl_802FEDDC & 0x200) {
                ((unsigned char*)p)[0x24] = 1U;
                p[0] = *(int*)(lbl_802BB0FC + 0x58);
            } else {
                ((unsigned char*)p)[0x24] = 0U;
                p[0] = *(int*)(lbl_802BB0FC + 0x58);
            }
            lbl_802FEDDC |= 0x800000;
            fn_80029208(lbl_802448E0);
        }
    }
    if (p[2] & 4) {
        if (p[2] & 2) {
            if (fn_800294AC(manager, (int)lbl_80230D7C + (index * 0x38) + (((unsigned char*)p)[0x24] * 0x1C), 0xB, 0, (int)fn_80032658, 0, 0, lbl_802FFD3C, 0, 1) != 0) {
                float volume = lbl_802FFD48;
                p[2] = (p[2] & 0xFFFFFFFD);
                fn_800300C0(0x18, volume, 3, -0x2000, 0);
            }
        }
        if ((lbl_802FEDDC & 0x08000000) && !(*(int*)(lbl_802BB0FC + 0x4C) & 2)) {
            lbl_802FEDDC &= ~0x08000000;
            Event_80032698 event;
            Pos_80032698 pos;
            event.type = 9;
            event.unk1 = 0;
            event.id = 0x83;
            pos.x = 0x10f8;
            pos.y = 0x3080;
            EventWord_80032698 next = *(EventWord_80032698*)&event;
            EventWord_80032698 location = *(EventWord_80032698*)&pos;
            *(int*)(lbl_802BB0FC + 0x7c) = next.value;
            *(int*)(lbl_802BB0FC + 0x80) = location.value;
            *(int*)(lbl_802BB0FC + 0x4c) |= 2;
            lbl_802FEE3C = 1;
            p[2] &= ~4;
            lbl_802FEDDC &= ~0x800000;
            fn_80029208(lbl_802448F8);
        }
    }
    if ((p[2] & 0x40000000) && (p[0] <= *(int*)(lbl_802BB0FC + 0x58))) {
        p[2] = (p[2] & 0xBFFFFFFF);
        if (!(lbl_802FEDDC & 0x100350)) {
            char* entry = lbl_80244870 + index * 0x1c;
            fn_800294AC(manager, (int)entry, 0xB, 0, 0, 0, 0, lbl_802FFD3C, 0, 1);
        }
    }
}
#pragma use_lmw_stmw reset
#pragma pop

extern "C" void fn_800329A0(void* p) {
    *(int*)((char*)p + 0xb4) = *(int*)(lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0xbc) |= 0x80000000;
    lbl_802FEDDC &= ~0x800000;
}

extern "C" void fn_800329CC(void* p) {
    *(unsigned int*)((char*)p + 0x8) = 0;
    *(unsigned char*)((char*)p + 0xc) = 0;
    *(unsigned char*)((char*)p + 0xd) = 0;
    *(unsigned char*)((char*)p + 0x25) = 0;
    *(unsigned int*)((char*)p + 0x20) = 0;
}

extern "C" int fn_80032EC4(unsigned char*, int, int);
extern unsigned char* lbl_80231794[];
#pragma push
#pragma use_lmw_stmw off
extern "C" unsigned char fn_80032DAC(unsigned char* self, int n) {
    
    unsigned char* table = lbl_80231794[lbl_802B7CA0[0x1419]];
    unsigned char* p = table;
    int i;
    unsigned int count = 0;
    for (i = 0; i < 36; i++, p++) {
        if (*p && fn_80032EC4(self, i, n)) count++;
    }
    unsigned int seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
    unsigned int pick = count * (seed & 0x7fff) >> 15;
    p = table;
    for (i = 0; i < 36; i++, p++) {
        if (*p && fn_80032EC4(self, i, n)) {
            if (pick != 0) pick--;
            else break;
        }
    }
    if (i != 36) return i;
    return 14;
}
#pragma pop
extern "C" int fn_80032EC4(unsigned char* self, int id, int n) {
    int i;
    for (i = 0; i < n; i++) {
        int v = self[i + 0x26];
        if (v == id) {
            return 0;
        }
    }
    return 1;
}

extern "C" int fn_800A1BE8(int);
#pragma push
#pragma use_lmw_stmw off
extern "C" unsigned char fn_80032EFC(unsigned char* p) {
    extern unsigned int lbl_802FC710;
    unsigned char i;
    unsigned char mask = 0;
    int count = 0;
    for (i = 0; i < 4; i++) {
        if ((*(unsigned int*)(lbl_802B7CA0 + 0x3444) & (1 << i)) &&
            (p[0x26] == fn_800A1BE8(i) || p[0x27] == fn_800A1BE8(i) ||
             p[0x28] == fn_800A1BE8(i) || p[0x29] == fn_800A1BE8(i))) {
            mask |= 1 << i;
            count++;
        }
    }
    if (count) {
        lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
        int pick = (count * (lbl_802FC710 & 0x7FFF)) >> 15;
        for (i = 0; i < 4; i++) {
            if (mask & (1 << i)) {
                if (pick != 0) pick--;
                else return i;
            }
        }
    }
    return 4;
}

extern "C" int fn_8002B484(void*, unsigned char, int);
extern "C" int fn_800218C4(void*);
extern "C" void fn_80033040(unsigned char* p) {
    int count = 0;
    for (unsigned char i = 0; i < 4; ++i) {
        if ((*(int*)(lbl_802B7CA0 + 0x3440) & (1 << i)) && fn_8002B484(p, i, 15)) ++count;
    }
    if (count || !((int (*)(char*))fn_8002185C)(lbl_802BB0FC) || fn_800218C4(lbl_802BB0FC) == 1) {
        *(int*)(p + 0xe0) = *(int*)(lbl_802BB0FC + 0x58);
        *(int*)(p + 0xe8) |= 0x10000;
        return;
    }
    int order[4];
    unsigned char excluded = p[0x193];
    int active = *(int*)(lbl_802B7CA0 + 0x3444);
    count = 0;
    for (int i = 0; i < 4; ++i) {
        order[i] = i;
        if ((active & (1 << i)) && !(excluded & (1 << i))) ++count;
    }
    int result;
    if (!count) result = -1;
    else {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3 - i; ++j) {
                if (!(*(int*)(lbl_802B7CA0 + 0x3444) & (1 << order[j+1]))) continue;
                if ((*(int*)(lbl_802B7CA0 + 0x3444) & (1 << order[j])) && !(excluded & (1 << order[j]))) {
                    if (fn_800220CC(j, 0) <= fn_800220CC(j+1, 0) || (excluded & (1 << order[j+1]))) continue;
                }
                int tmp = order[j];
                order[j] = order[j+1];
                order[j+1] = tmp;
            }
        }
        result = order[0];
    }
    if (result < 0) p[0x194] = 0;
    else p[0x194] = result;
    *(int*)(p + 0xe8) |= 0x2000;
    if (!lbl_802FEE44) {
        lbl_802FEE44 = 1;
        lbl_802FEE43 |= 4;
        lbl_802FEE30 |= 0x8000;
    }
}

#pragma pop

extern "C" void fn_800332BC(void* p) {
    *(unsigned int*)((char*)p + 0xe8) |= 0x80;
}

extern "C" void fn_800332CC(void* p) {
    *(void**)((char*)p + 0xe0) = *(void**)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0xe8) |= 0x20000;
}

extern "C" void fn_800332EC(void* p) {
    *(unsigned int*)((char*)p + 0xe8) |= 0x1000000;
    *(unsigned int*)((char*)p + 0xe8) |= 0x400000;
    fn_8002A3CC(p, (char*)p + 0xfc, 0x46, 0x1);
}

extern "C" void fn_80033330(void* p) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x118) = *(unsigned int*)((char*)p + 0x11c);
    *(unsigned int*)((char*)p + 0xe0) = *(unsigned int*)((char*)lbl_802BB0FC + 0x58) + 0xfa0;
}

extern "C" unsigned char lbl_802FEE50;
extern "C" char lbl_80244C10[];
extern "C" char lbl_80244C30[];
extern "C" void fn_80029208(const char*, ...);
extern "C" void fn_80033350(void* p) {
    lbl_802FEE50 = 1;
    *(unsigned int*)((char*)p + 0xe8) |= 0x20040;
    if (*(int*)((char*)p + 0x11c) >= 3) {
        *(int*)((char*)p + 0x128) = 0x1e;
        *(int*)((char*)p + 0x12c) = *(int*)((char*)p + 0x11c) - 3;
    }
    fn_80029208(lbl_80244C10);
}

extern "C" void fn_800333B4(void* p) {
    *(int*)(lbl_802BB0FC + 0x118) = *(int*)((char*)p + 0x11c);
}

extern "C" void fn_800333C8(void* p) {
    lbl_802FEE50 = 1;
    *(int*)((char*)p + 0xe0) = *(int*)(lbl_802BB0FC + 0x58) + 2500;
    *(unsigned int*)((char*)p + 0xe8) |= 0x2001040;
    fn_8002F228(6);
    *(int*)((char*)p + 0x128) = 0x1e;
    *(int*)((char*)p + 0x12c) = *(int*)((char*)p + 0x11c) - 3;
    fn_80029208(lbl_80244C30);
}

extern "C" void fn_80033ADC(void*, void*);
extern float lbl_802FFD48;
extern int lbl_80244A88[];
extern "C" void fn_80033448(void* p) {
    if (*(int*)((char*)lbl_802BB0FC + 0x118) < 6) {
        *(unsigned char*)((char*)p + 0xef) = 0;
    } else if (*(int*)((char*)lbl_802BB0FC + 0x118) < 8) {
        *(unsigned char*)((char*)p + 0xef) = 1;
    } else {
        *(unsigned char*)((char*)p + 0xef) = 2;
    }
    fn_800300C0(0x18, lbl_802FFD48, lbl_80244A88[*(unsigned char*)((char*)p + 0xef)], 0x2000, 0);
}

extern "C" void fn_800334C8(void* p) {
    *(unsigned int*)((char*)p + 0xe8) |= 0x100000;
    *(unsigned int*)((char*)p + 0xe8) &= 0xf7ffffff;
    *(unsigned int*)((char*)p + 0xe8) |= 0x20000000;
    fn_8002A3CC(p, (char*)p + 0xf0, 0x45, 1);
    fn_8002A3CC(p, (char*)p + 0xfc, 0x46, 1);
    if (!lbl_802FEE44) {
        lbl_802FEE44 = 1;
        lbl_802FEE43 |= 4;
        lbl_802FEE30 |= 0x8000;
    }
}

extern "C" void fn_800335B4(void* p) {
    *(unsigned int*)((char*)p + 0xe8) |= 0x20000000;
}

extern "C" void fn_800335C4(void* p) {
    *(unsigned int*)((char*)p + 0xe8) |= 0x200000;
    *(unsigned int*)((char*)p + 0xe8) |= 0x10000000;
    fn_8002A3CC(p, (char*)p + 0xfc, 0x46, 1);
    if (!lbl_802FEE44) {
        lbl_802FEE44 = 1;
        lbl_802FEE43 |= 4;
        lbl_802FEE30 |= 0x8000;
    }
}

extern "C" void fn_80033634(void* p) {
    *(unsigned int*)((char*)p + 0xe8) |= 0x20000000;
}

extern "C" void fn_80033644(void* p) {
    fn_8002E3C4(p, 0);
}

extern "C" void fn_80033668(void* p) {
    *(unsigned int*)((char*)p + 0xe8) |= 0x40000000;
}

extern "C" void fn_80033678(void* p) {
    *(unsigned int*)((char*)p + 0xe8) |= 0x80000000;
    *(int*)((char*)p + 0xe0) = *(int*)(lbl_802BB0FC + 0x58) + 4000;
    fn_8002A3CC(p, (char*)p + 0xf0, 0x46, 1);
    if (!lbl_802FEE44) {
        lbl_802FEE44 = 1;
        lbl_802FEE43 |= 4;
        lbl_802FEE30 |= 0x8000;
    }
}

extern "C" void fn_800336F0(void* p) {
    fn_80033ADC((char*)p + 0xe0, p);
}

extern unsigned int lbl_802FEDE0;
extern char lbl_80244C68[];
extern char lbl_80246138[];
extern "C" void fn_800358E4(void* a, void* b);
extern "C" void fn_80033ADC(void* p, void*) {
    lbl_802FEDE0 |= 0x400;
    *(unsigned int*)((char*)p + 0x8) &= ~4;
    *(unsigned int*)(lbl_802BB0FC + 0x118) = 0;
    *(unsigned int*)(lbl_802BB0FC + 0xf8) &= ~1;
    if (!lbl_802FEE44) {
        lbl_802FEE44 = 1;
        lbl_802FEE43 |= 4;
        lbl_802FEE30 |= 0x8000;
    }
    fn_80029208(lbl_80244C68);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800348C4(unsigned char* p) {
    extern int fn_8002185C(void*);
    extern int fn_800220CC(int, int);
    int count = 0;
    for (unsigned char i = 0; i < 4; i++) {
        if ((*(int*)(lbl_802B7CA0 + 0x3440) & (1 << i)) && fn_8002B484(p, i, 15))
            count++;
    }
    if (count || fn_8002185C(lbl_802BB0FC) == 0 || fn_800218C4(lbl_802BB0FC) == 1) {
        *(int*)(p + 0x198) = *(int*)(lbl_802BB0FC + 0x58);
        *(int*)(p + 0x1a0) |= 0x1000;
        return;
    }
    int i, j;
    int n = 0;
    int* status = (int*)(p + 0x1f0);
    int order[4];
    int* slots = order;
    int result;
    for (i = 0; i < 4; i++) {
        order[i] = i;
        if ((*(int*)(lbl_802B7CA0 + 0x3444) & (1 << i)) && !status[i])
            n++;
    }
    if (!n) {
        result = -1;
    } else {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3 - i; j++) {
                if ((*(int*)(lbl_802B7CA0 + 0x3444) & (1 << slots[j+1])) &&
                    (!(*(int*)(lbl_802B7CA0 + 0x3444) & (1 << slots[j])) || status[slots[j]] ||
                     (fn_800220CC(slots[j], 0) > fn_800220CC(slots[j+1], 0) && !status[slots[j+1]]))) {
                    int tmp = slots[j];
                    slots[j] = slots[j+1];
                    slots[j+1] = tmp;
                }
            }
        }
        result = order[0];
    }
    if (result < 0) p[0x23f] = 0;
    else p[0x23f] = result;
    *(int*)(p + 0x1a0) |= 0x100000;
    if (!lbl_802FEE44) {
        lbl_802FEE44 = 1;
        lbl_802FEE43 |= 4;
        lbl_802FEE30 |= 0x8000;
    }
}
#pragma pop
extern "C" void fn_80034B54(void) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x454) = 4;
}

extern "C" void fn_80034B68(void* p) {
    char* base;
    *(int*)((char*)p + 0x198) = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x3c)) + *(int*)((base = lbl_802BB0FC) + 0x58);
    *(unsigned int*)((char*)p + 0x1a0) |= 0x2000;
    *(unsigned int*)(base + 0x454) = 0xe;
}

extern "C" void fn_80034BBC(void* p) {
    fn_8002A3CC(p, (char*)p + 0x1b4, 0x4b, 1);
    *(unsigned int*)((char*)lbl_802BB0FC + 0x454) = 6;
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80;
}

extern "C" void fn_80034C10(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x4000;
    *(unsigned char*)((char*)p + 0x240) |= 2;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x454) = 8;
}

extern "C" void fn_80034C3C(void* p) {
    *(int*)((char*)p + 0x238) = *(int*)((char*)lbl_802BB0FC + 0x58) + 0x1388;
    *(int*)((char*)p + 0x214) = *(int*)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0x1a0) |= 0x8000;
}

extern "C" void fn_80034C68(void) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x454) = 4;
}

extern "C" void fn_8002F228(int);
extern "C" void fn_80034C7C(void* p) {
    fn_8002F228(3);
    *(int*)((char*)p + 0x198) = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x40)) + *(int*)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0x1a0) |= 0x20000;
    *(int*)((char*)p + 0x21c) = *(int*)((char*)lbl_802BB0FC + 0x58) + 0x1f4;
    *(unsigned int*)((char*)p + 0x1a0) |= 0x400000;
    fn_8002A3CC(p, (char*)p + 0x1b4, 0x4c, 1);
    *(unsigned int*)((char*)lbl_802BB0FC + 0x454) = 0x11;
}

extern "C" void fn_80034D28(void* p) {
    char* base = lbl_802BB0FC;
    *(int*)((char*)p + 0x198) = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x48)) + *(int*)(base + 0x58);
    *(unsigned int*)((char*)p + 0x1a0) |= 0x40000;
    fn_8002A3CC(p, (char*)p + 0x1a8, 0x4a, 1);
    *(unsigned int*)(base + 0x454) = 0xe;
}

extern "C" void fn_80034DA4(void) {
    *(unsigned int*)((char*)lbl_802BB0FC + 0x454) = 6;
}

extern unsigned char lbl_802FC0B8[3];
extern "C" void fn_80034DB8(char* p) {
    int index = *(int*)(lbl_802BB0FC + 0x12c);
    int count = lbl_802B7CA0[index + 0x3f9] + 1;
    if ((unsigned char)count >= lbl_802FC0B8[index])
        count = 0;
    lbl_802B7CA0[index + 0x3f9] = count;
    if (((unsigned char*)lbl_802BB0FC)[0xee]) {
        *(int*)(p + 0x198) = *(int*)(lbl_802BB0FC + 0x58) + (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x4c));
        *(int*)(p + 0x1a0) |= 0x200000;
    } else if (index + 1 < 3 || ((unsigned char*)lbl_802BEF44)[0x62]) {
        *(int*)(p + 0x198) = *(int*)(lbl_802BB0FC + 0x58) + (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x4c));
        *(int*)(p + 0x1a0) |= 0x1000;
        *(int*)(lbl_802BB0FC + 0x12c) = (index + 1) % 3;
    } else {
        *(int*)(p + 0x198) = *(int*)(lbl_802BB0FC + 0x58) + (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x50));
        *(int*)(p + 0x1a0) |= 0x80000;
        *(int*)(p + 0x220) = 0;
        if (!lbl_802FEE44) {
            lbl_802FEE44 = 1;
            lbl_802FEE43 |= 4;
            lbl_802FEE30 |= 0x8000;
            *(int*)(lbl_802BB0FC + 0x454) = 8;
        }
    }
}

extern "C" void fn_80034F50(char *p)
{
  char *timer;
  int delay, time;
  int count = *((int *) (lbl_802BB0FC + 0x12c));
  if (((count + 1) < 3) || (*((unsigned char *) (lbl_802BEF44 + 0x62))))
  {
    *((int *) (p + 0x198)) = ((int) (lbl_802FFD44 * (*((float *) (lbl_802BEF44 + 0x4c))))) + (*((int *) (timer = lbl_802BB0FC + 0x58)));
    *((unsigned int *) (p + 0x1a0)) |= 0x1000;
    *((int *) (lbl_802BB0FC + 0x12c)) = (count + 1) % 3;
  }
  else
  {
    *((int *) (p + 0x198)) = ((int) (lbl_802FFD44 * (*((float *) (lbl_802BEF44 + 0x50))))) + (time = (*((int *) (lbl_802BB0FC + 0x58))));
    *((unsigned int *) (p + 0x1a0)) |= 0x80000;
    *((int *) (p + 0x220)) = 0;
    if (!lbl_802FEE44)
    {
      lbl_802FEE44 = 1;
      lbl_802FEE43 |= 4;
      lbl_802FEE30 |= 0x8000;
    }
  }
}

#pragma push
#pragma use_lmw_stmw off
static inline int shouldSwap_80035054(int a, int b, int* score, int* time, int* rank) {
    int mask = *(int*)(lbl_802B7CA0 + 0x3444);
    if (!(mask & (1 << b))) return 0;
    if (!(mask & (1 << a))) return 1;
    if (score[a] < score[b]) return 1;
    if (score[a] == score[b]) {
        if (rank[a] > rank[b]) return 1;
        if (rank[a] == rank[b] && time[a] > time[b]) return 1;
    }
    return 0;
}

static inline int selectPlayer_800372E4(int* score, int* time, int* rank) {
    int order[4];
    int n = 0;
    for (int i = 0; i < 4; i++) {
        order[i] = i;
        if (score[i] >= 1) n++;
    }
    if (n == 0) {
        return -1;
    } else {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3 - i; j++) {
                int a = order[j], b = order[j+1];
                if (shouldSwap_80035054(a, b, score, time, rank)) {
                    order[j] = b;
                    order[j+1] = a;
                }
            }
        }
        return order[0];
    }
}

#pragma push
#pragma inline_depth(8)
#pragma use_lmw_stmw off
extern "C" void fn_80035054(unsigned char* p) {
    extern int fn_8002185C(void*);
    int player = 0;
    unsigned char* q = p + 0x198;
    *(int*)(p + 0x1a0) |= 0x80000;
    p[0x23e] = 4;
    p[0x23f] = 4;
    if (fn_8002185C(lbl_802BB0FC) > 1) {
        int* score = (int*)(q + 0x48);
        int* time = (int*)(q + 0x38);
        int* rank = (int*)(q + 0x68);
        int order[4];
        int n = 0;
        int result;
        for (int i = 0; i < 4; i++) {
            order[i] = i;
            if (score[i] >= 1) n++;
        }
        if (n == 0) {
            result = -1;
        } else {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3 - i; j++) {
                    int a = order[j], b = order[j+1];
                    if (shouldSwap_80035054(a, b, score, time, rank)) {
                        order[j] = b;
                        order[j+1] = a;
                    }
                }
            }
            result = order[0];
        }
        player = result;
        if (result >= 0) {
            q[12] = result;
            *(int*)(q + 0x88) = 1;
            q[0xa6] = result;
        } else {
            *(int*)(q + 0x88) = 5;
        }
    } else {
        *(int*)(q + 8) |= 0x80000;
        *(int*)(q + 0x88) = 11;
        for (unsigned char i = 0; i < 4; i++) {
            if (*(int*)(lbl_802B7CA0 + 0x3440) & (1 << i)) {
                q[12] = i;
                if (((int*)(q + 0x48))[i]) {
                    *(int*)(q + 0x88) = 9;
                    player = i;
                    q[0xa6] = i;
                } else {
                    *(int*)(q + 0x88) = 11;
                }
                break;
            }
        }
    }
    int value = ((int*)(q + 0x48))[(unsigned char)player];
    if (value == 3) q[15] = 0;
    else if (value == 2) q[15] = 1;
    else q[15] = 2;
    fn_8002A3CC(p, q + 0x1c, 70, 1);
}
#pragma pop

extern "C" void fn_80035304(void* p) {
    fn_800300C0(0x18, lbl_802FFD48, lbl_80244A88[*(unsigned char*)((char*)p + 0x1a7)], 0x2000, 0);
}

extern "C" void fn_80035348(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    if (*(unsigned char*)((char*)p + 0x23f) < 4) {
        *(unsigned char*)((char*)p + 0x1a4) = *(unsigned char*)((char*)p + 0x23f);
        *(unsigned int*)((char*)p + 0x220) = 2;
    } else {
        *(unsigned int*)((char*)p + 0x220) = 6;
    }
    *(unsigned int*)((char*)p + 0x1a0) |= 0x40000000;
    *(int*)((char*)p + 0x198) = (int)(*(float*)((char*)lbl_802BEF44 + 0x58) * lbl_802FFD44) + *(int*)((char*)lbl_802BB0FC + 0x58);
}

extern "C" void fn_800353C4(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 3;
}

extern float lbl_802FFD4C;
extern "C" void fn_800353DC(void) {
    fn_800300C0(0x18, 0.6f, 0x80, 0x2000, 0);
}

extern "C" void fn_80035410(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 0x4;
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000000;
    fn_8002A3CC(p, (char*)p + 0x1b4, 0x46, 0x1);
}

extern "C" void fn_8003545C(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 0x6;
}

extern "C" void fn_80035474(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 0x6;
}

extern "C" void fn_8003548C(void* p) {
    fn_8002E3C4(p, 0);
}

extern "C" void fn_800354B0(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 0x7;
}

extern "C" void fn_800354C8(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 0x8;
    *(int*)((char*)p + 0x198) = *(int*)(lbl_802BB0FC + 0x58) + 0x1194;
    fn_8002A3CC(p, (char*)p + 0x1a8, 0x46, 0x1);
}

extern "C" void fn_8003551C(void* p) {
    fn_800358E4((char*)p + 0x198, p);
}

extern "C" void fn_80035544(void* p) {
    char* base;
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 6;
    *(unsigned int*)((char*)p + 0x1a0) |= 0x40000000;
    *(int*)((char*)p + 0x198) = (int)(lbl_802FFD44 * *(float*)((char*)lbl_802BEF44 + 0x58)) + *(int*)((base = (char*)lbl_802BB0FC) + 0x58);
}

extern "C" void fn_800355A4(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 4;
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000000;
}

extern "C" void fn_800355C8(void* p) {
    *(unsigned int*)((char*)p + 0x1a0) |= 0x80000;
    *(unsigned int*)((char*)p + 0x220) = 0x6;
}

extern "C" unsigned char fn_800355E0(void* p, int count, int start) {
    unsigned char* flags = lbl_802B7CA0;
    int i;
    int left = 0;
    for (i = start; i < count + start; i++) {
        int bits = flags[0x3fd + i / 8];
        int mask = 1 << (i % 8);
        if (!(bits & mask)) {
            left++;
        }
    }
    if (left == 0) {
        for (i = start; i < count + start; i++) {
            int bits = flags[0x3fd + i / 8];
            flags[0x3fd + i / 8] = bits & ~(1 << (i % 8));
        }
        left = count;
    }
    unsigned int seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
    int index = left * (seed & 0x7fff) >> 15;
    for (i = start; i < count + start; i++) {
        int bits = flags[0x3fd + i / 8];
        int mask = 1 << (i % 8);
        if (!(bits & mask)) {
            if (index) {
                index--;
            } else {
                flags[0x3fd + i / 8] = bits | mask;
                return i - start;
            }
        }
    }
    return 0;
}

extern "C" unsigned short fn_80036C54(int i, int j) {
    return *(unsigned short*)(lbl_80245224 + i * 0x14 + j * 2 + 8);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_80036C74(unsigned char* p) {
    extern int fn_8002185C(void*);
    extern int fn_800220CC(int, int);
    int count = 0;
    for (unsigned char i = 0; i < 4; i++) {
        if ((*(int*)(lbl_802B7CA0 + 0x3440) & (1 << i)) && fn_8002B484(p, i, 15))
            count++;
    }
    if (count || fn_8002185C(lbl_802BB0FC) == 0 || fn_800218C4(lbl_802BB0FC) == 1) {
        *(int*)(p + 0x244) = *(int*)(lbl_802BB0FC + 0x58);
        *(int*)(p + 0x24c) |= 0x1000;
        return;
    }
    int j, i;
    int n = 0;
    int mask = *(int*)(lbl_802B7CA0 + 0x3444);
    int* status = (int*)(p + 0x29c);
    int order[4];
    int* slots = order;
    int result;
    for (i = 0; i < 4; i++) {
        order[i] = i;
        if ((mask & (1 << i)) && !status[i])
            n++;
    }
    if (!n) {
        result = -1;
    } else {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3 - i; j++) {
                if ((*(int*)(lbl_802B7CA0 + 0x3444) & (1 << slots[j+1])) &&
                    (!(*(int*)(lbl_802B7CA0 + 0x3444) & (1 << slots[j])) || status[slots[j]] ||
                     (fn_800220CC(slots[j], 0) > fn_800220CC(slots[j+1], 0) && !status[slots[j+1]]))) {
                    int tmp = slots[j];
                    slots[j] = slots[j+1];
                    slots[j+1] = tmp;
                }
            }
        }
        result = order[0];
    }
    if (result < 0) p[0x301] = 0;
    else p[0x301] = result;
    *(int*)(p + 0x24c) |= 0x10000000;
    if (!lbl_802FEE44) {
        lbl_802FEE44 = 1;
        lbl_802FEE43 |= 4;
        lbl_802FEE30 |= 0x8000;
    }
}
#pragma pop

extern "C" void fn_80036F04(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x80;
}

extern "C" void fn_80036F14(void* p) {
    float f;
    f = lbl_802FFD44 * *(float*)((char*)lbl_802BEF44 + 0x6c);
    *(int*)((char*)p + 0x244) = (int)f + *(int*)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0x24c) |= 0x2000;
    if (*(int*)((char*)lbl_802BB0FC + 0x12c) == 2 && *(unsigned char*)((char*)p + 0x303) == 0) {
        *(unsigned int*)((char*)lbl_802BB0FC + 0x454) = 8;
    }
    *(unsigned int*)((char*)p + 0x24c) |= 0x200;
}

extern "C" void fn_80036F8C(void* p) {
    *(int*)((char*)p + 0x244) = *(int*)((char*)lbl_802BB0FC + 0x58) + 500;
    *(int*)((char*)p + 0x2e0) = *(int*)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0x24c) |= 0x4000;
}

extern "C" void fn_80036FB8(void* p) {
    *(int*)((char*)p + 0x244) = *(int*)((char*)lbl_802BB0FC + 0x58) + 500;
    *(int*)((char*)p + 0x2e0) = *(int*)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0x24c) |= 0x8000;
}

extern "C" void fn_80036FE4(void* p) {
    float f = lbl_802FFD44 * *(float*)((char*)lbl_802BEF44 + 0x88);
    *(int*)((char*)p + 0x244) = (int)f + *(int*)((char*)lbl_802BB0FC + 0x58);
    *(int*)((char*)p + 0x2e0) = *(int*)((char*)lbl_802BB0FC + 0x58);
    *(unsigned int*)((char*)p + 0x24c) |= 0x10000;
}

extern "C" void fn_80037038(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100;
    *(int*)((char*)p + 0x244) = *(int*)((char*)lbl_802BB0FC + 0x58) + 1000;
    fn_8002A3CC(p, (char*)p + 0x254, 0x4c, 0x1);
}

extern "C" void fn_80037084(unsigned char* p) {
    (*(int*)(lbl_802BB0FC + 0x12c))++;
    if (*((unsigned char*)lbl_802BB0FC + 0xee)) {
        int delay = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x7c));
        *(int*)(p + 0x244) = delay + *(int*)(lbl_802BB0FC + 0x58);
        *(unsigned int*)(p + 0x24c) |= 0x20000000;
    } else if (*(int*)(lbl_802BB0FC + 0x12c) < 3) {
        int delay = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x7c));
        *(int*)(p + 0x244) = delay + *(int*)(lbl_802BB0FC + 0x58);
        *(unsigned int*)(p + 0x24c) |= 0x1000;
        if (!p[0x303]) {
            *(int*)(lbl_802BB0FC + 0x454) = 14;
        } else {
            *(int*)(lbl_802BB0FC + 0x454) = 17;
        }
    } else {
        int delay = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x80));
        *(int*)(p + 0x244) = delay + *(int*)(lbl_802BB0FC + 0x58);
        *(unsigned int*)(p + 0x24c) |= 0x100000;
        *(int*)(p + 0x2ec) = 0;
        if (p[0x303]) {
            *(int*)(lbl_802BB0FC + 0x454) = 8;
        } else {
            *(int*)(lbl_802BB0FC + 0x454) = 17;
        }
        if (!lbl_802FEE44) {
            lbl_802FEE44 = 1;
            lbl_802FEE43 |= 4;
            lbl_802FEE30 |= 0x8000;
        }
    }
}

extern "C" void fn_800371DC(unsigned char* p) {
    if (*(int*)(lbl_802BB0FC + 0x12c) < 3) {
        int delay = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x7c));
        *(int*)(p + 0x244) = delay + *(int*)(lbl_802BB0FC + 0x58);
        *(unsigned int*)(p + 0x24c) |= 0x1000;
        if (!p[0x303]) {
            *(int*)(lbl_802BB0FC + 0x454) = 14;
        } else {
            *(int*)(lbl_802BB0FC + 0x454) = 17;
        }
    } else {
        int delay = (int)(lbl_802FFD44 * *(float*)(lbl_802BEF44 + 0x80));
        *(int*)(p + 0x244) = delay + *(int*)(lbl_802BB0FC + 0x58);
        *(unsigned int*)(p + 0x24c) |= 0x100000;
        *(int*)(p + 0x2ec) = 0;
        if (p[0x303]) {
            *(int*)(lbl_802BB0FC + 0x454) = 8;
        } else {
            *(int*)(lbl_802BB0FC + 0x454) = 17;
        }
        if (!lbl_802FEE44) {
            lbl_802FEE44 = 1;
            lbl_802FEE43 |= 4;
            lbl_802FEE30 |= 0x8000;
        }
    }
}

#pragma push
#pragma inline_depth(8)
#pragma use_lmw_stmw off
extern "C" void fn_800372E4(unsigned char* p) {
    extern int fn_8002185C(void*);
    int player = 0;
    unsigned char* q = p + 0x244;
    *(int*)(p + 0x24c) |= 0x100000;
    p[0x300] = 4;
    p[0x301] = 4;
    if (fn_8002185C(lbl_802BB0FC) > 1) {
        int* rank = (int*)(q + 0x78);
        int* score = (int*)(q + 0x48);
        int* time = (int*)(q + 0x38);
        int result = selectPlayer_800372E4(score, time, rank);
        player = result;
        if (result >= 0) {
            q[12] = result;
            *(int*)(q + 0xa8) = 1;
            q[0xbc] = result;
        } else {
            *(int*)(q + 0xa8) = 5;
        }
    } else {
        *(int*)(q + 8) |= 0x100000;
        *(int*)(q + 0xa8) = 11;
        for (unsigned char i = 0; i < 4; i++) {
            if (*(int*)(lbl_802B7CA0 + 0x3440) & (1 << i)) {
                q[12] = i;
                if (((int*)(q + 0x48))[i]) {
                    *(int*)(q + 0xa8) = 9;
                    player = i;
                    q[0xbc] = i;
                } else {
                    *(int*)(q + 0xa8) = 11;
                }
                break;
            }
        }
    }
    if (q[0xbc] != 4) {
        lbl_802BB0FC[0x16c + q[0xbc]] |= (unsigned char)(1 << q[0xbc]);
    }
    int value = ((int*)(q + 0x48))[(unsigned char)player];
    if (value == 3) q[15] = 0;
    else if (value == 2) q[15] = 1;
    else q[15] = 2;
    fn_8002A3CC(p, q + 0x10, 69, 1);
    fn_8002A3CC(p, q + 0x1c, 70, 1);
}
#pragma pop

extern "C" void fn_800375D8(void* p) {
    int* tbl = lbl_80244A88;
    float f = lbl_802FFD48;
    fn_800300C0(0x18, f, tbl[*(unsigned char*)((char*)p + 0x253)], 0x2000, 0);
}

extern "C" void fn_8003761C(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    if (*(unsigned char*)((char*)p + 0x301) < 4) {
        *(unsigned char*)((char*)p + 0x250) = *(unsigned char*)((char*)p + 0x301);
        *(unsigned int*)((char*)p + 0x2ec) = 2;
    } else {
        *(unsigned int*)((char*)p + 0x2ec) = 6;
    }
    float fVar1 = lbl_802FFD44;
    *(unsigned int*)((char*)p + 0x24c) |= 0x40000000;
    *(int*)((char*)p + 0x244) = (int)(fVar1 * *(float*)(lbl_802BEF44 + 0x8c)) + *(int*)((char*)lbl_802BB0FC + 0x58);
}

extern "C" void fn_80037698(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(unsigned int*)((char*)p + 0x2ec) = 3;
}

extern "C" void fn_800376B0(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(unsigned int*)((char*)p + 0x2ec) = 4;
    *(unsigned int*)((char*)p + 0x24c) |= 0x80000000;
    fn_8002A3CC(p, (char*)p + 0x260, 0x46, 0x1);
}

extern "C" void fn_800376FC(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(unsigned int*)((char*)p + 0x2ec) = 6;
}

extern "C" void fn_80037714(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(unsigned int*)((char*)p + 0x2ec) = 6;
}

extern "C" void fn_8003772C(void* p) {
    fn_8002E3C4(p, 0);
}

extern "C" void fn_80037750(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(unsigned int*)((char*)p + 0x2ec) = 7;
}

extern "C" void fn_80037768(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(unsigned int*)((char*)p + 0x2ec) = 0x8;
    *(int*)((char*)p + 0x244) = *(int*)(lbl_802BB0FC + 0x58) + 0x1194;
    fn_8002A3CC(p, (char*)p + 0x254, 0x46, 0x1);
}

extern "C" void fn_8003793C(void* a, void* b);
extern unsigned short lbl_802272D4[];
extern "C" void fn_800377BC(void* p) {
    fn_8003793C((char*)p + 0x244, p);
}

extern "C" void fn_800377E4(void* p) {
    char* base = (char*)lbl_802BB0FC;
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(int*)((char*)p + 0x2ec) = 6;
    *(unsigned int*)((char*)p + 0x24c) |= 0x40000000;
    *(int*)((char*)p + 0x244) = (int)(lbl_802FFD44 * *(float*)((char*)lbl_802BEF44 + 0x8c)) + *(int*)(base + 0x58);
}

extern "C" void fn_80037844(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(int*)((char*)p + 0x2ec) = 4;
    *(unsigned int*)((char*)p + 0x24c) |= 0x80000000;
}

extern "C" void fn_80037868(void* p) {
    *(unsigned int*)((char*)p + 0x24c) |= 0x100000;
    *(unsigned int*)((char*)p + 0x2ec) = 6;
}

extern "C" void fn_80037880(void* p) {
    *(unsigned int*)((char*)p + 0x8) = 0;
    *(unsigned char*)((char*)p + 0xc) = 0;
    *(unsigned char*)((char*)p + 0xd) = 0;
    *(unsigned int*)((char*)p + 0x28) = 0;
    *(unsigned int*)((char*)p + 0x38) = 0;
    *(unsigned int*)((char*)p + 0x48) = 0;
    *(unsigned int*)((char*)p + 0x58) = 0;
    *(unsigned char*)((char*)p + 0xc1) = 0;
    *(unsigned char*)((char*)p + 0xb8) = 0;
    *(unsigned int*)((char*)p + 0x78) = 0;
    *(unsigned int*)((char*)p + 0x2c) = 0;
    *(unsigned int*)((char*)p + 0x3c) = 0;
    *(unsigned int*)((char*)p + 0x4c) = 0;
    *(unsigned int*)((char*)p + 0x5c) = 0;
    *(unsigned char*)((char*)p + 0xc2) = 0;
    *(unsigned char*)((char*)p + 0xb9) = 0;
    *(unsigned int*)((char*)p + 0x7c) = 0;
    *(unsigned int*)((char*)p + 0x30) = 0;
    *(unsigned int*)((char*)p + 0x40) = 0;
    *(unsigned int*)((char*)p + 0x50) = 0;
    *(unsigned int*)((char*)p + 0x60) = 0;
    *(unsigned char*)((char*)p + 0xc3) = 0;
    *(unsigned char*)((char*)p + 0xba) = 0;
    *(unsigned int*)((char*)p + 0x80) = 0;
    *(unsigned int*)((char*)p + 0x34) = 0;
    *(unsigned int*)((char*)p + 0x44) = 0;
    *(unsigned int*)((char*)p + 0x54) = 0;
    *(unsigned int*)((char*)p + 0x64) = 0;
    *(unsigned char*)((char*)p + 0xc4) = 0;
    *(unsigned char*)((char*)p + 0xbb) = 0;
    *(unsigned int*)((char*)p + 0x84) = 0;
    *(unsigned char*)((char*)p + 0xbe) = 0;
    *(unsigned char*)((char*)p + 0xc0) = 0;
    *(unsigned int*)((char*)lbl_802BB0FC + 0x12c) = 0;
    if (*(unsigned char*)((char*)lbl_802BB0FC + 0xee) == 0) {
        return;
    }
    *(unsigned short*)((char*)p + 0xb4) = lbl_802272D4[*(unsigned int*)((char*)lbl_802BB0FC + 0x70)];
}

extern "C" void fn_8003793C(void* p, void*) {
    lbl_802FEDE0 |= 0x400;
    *(unsigned int*)((char*)p + 0x8) &= ~4;
    if (!lbl_802FEE44) {
        lbl_802FEE44 = 1;
        lbl_802FEE43 |= 4;
        lbl_802FEE30 |= 0x8000;
    }
    *(unsigned int*)(lbl_802BB0FC + 0xf8) &= ~0x20;
    fn_80029208(lbl_80246138);
}

extern "C" void fn_8003916C(void* p) {
    char* c = (char*)p;
    *(int*)(c + 0x8) = 0;
    *(unsigned char*)(c + 0xc) = 0;
    *(unsigned char*)(c + 0xd) = 0;
    *(int*)(c + 0x34) = 0;
    *(unsigned char*)(c + 0x40) = 0;
    *(int*)(c + 0x24) = 0;
    *(int*)(c + 0x28) = 0;
    *(int*)(c + 0x2c) = 0;
    *(int*)(c + 0x30) = 0;
    *(unsigned char*)(c + 0x41) = 1;
}

extern "C" void fn_800399CC(int* p) {
    short* e;
    int i;
    p[0] = lbl_802444F4[lbl_802B7CA0[0x1419]];
    p[3] = lbl_80244524[lbl_802B7CA0[0x1419]];
    e = (short*)p[0];
    for (i = 0; i < p[3]; i++) {
        e[2] = e[2] & 1;
        e += 4;
    }
    p[6] = 0;
}

extern "C" void fn_80039A3C(int* p, int x, short* q) {
    short* e;
    int i;
    int n = 0;
    int cnt = 0;
    short qx = q[0];
    short qy = q[1];
    short r = *(short*)(lbl_802BEF44 + 0x198);
    e = (short*)p[0];
    for (i = 0; i < p[3]; i++) {
        if (e[0] - qx >= -r && e[0] - qx <= r && e[1] - qy >= -r && e[1] - qy <= r) {
            e[2] = e[2] | 0x1000;
            cnt++;
            if (!(e[2] & 0x8000)) {
                n++;
            }
        }
        e += 4;
    }
    fn_80039CB8(p, x, cnt, n);
}

extern "C" int fn_80039AF0(void* p, int x, int idx) {
    short* e;
    short px, py, r;
    int hits, cnt, i;
    if ((*(unsigned int*)((char*)lbl_802B7CA0 + 0x3440) & (1 << idx)) == 0) {
        return 0;
    }
    e = *(short**)p;
    px = *(short*)((char*)lbl_802BB0FC + idx * 0x4c + 0x1a4);
    r = *(short*)((char*)lbl_802BEF44 + 0x198);
    hits = 0;
    py = *(short*)((char*)lbl_802BB0FC + idx * 0x4c + 0x1a6);
    cnt = 0;
    for (i = 0; i < *(int*)((char*)p + 0xc); i++) {
        int d = e[0] - px;
        if (d >= -r && d <= r) {
            d = e[1] - py;
            if (d >= -r && d <= r) {
                hits++;
                e[2] |= 0x1000;
                if (!(e[2] & 0x8000)) {
                    cnt++;
                }
            }
        }
        e += 4;
    }
    fn_80039CB8(p, x, hits);
}

extern "C" int fn_80039BD4(int* p, int x, int idx) {
    short* minx;
    short* miny;
    short* maxx;
    short* maxy;
    int i;
    short* e;
    int n = 0;
    int cnt = 0;
    if (idx < 0 || idx >= 0x24) {
        return 0;
    }
    minx = (short*)((char*)lbl_802BEE18 + idx * 8);
    miny = minx + 1;
    maxx = minx + 2;
    maxy = minx + 3;
    e = (short*)p[0];
    for (i = 0; i < p[3]; i++) {
        if (e[0] >= *minx && e[1] >= *miny && e[0] < *maxx && e[1] < *maxy) {
            cnt++;
            e[2] = e[2] | 0x1000;
            if (!(e[2] & 0x8000)) {
                n++;
            }
        }
        e += 4;
    }
    return fn_80039CB8(p, x, cnt, n);
}

extern "C" int fn_80039CB8(void* p, int player, int total, int count) {
    int result = 1;
    if (!total) {
        result = 0;
    }
    if (!count) {
            short* e = *(short**)p;
            for (int i = 0; i < *(int*)((char*)p + 12); e += 4, i++) {
                if (e[2] & 0x1000) {
                    e[2] &= ~0x8000;
                }
                count = total;
            }
        }
    unsigned int seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
    int pick = (count * (seed & 0x7fff)) >> 15;
    short* e = *(short**)p;
    int pending = 1;
    for (int i = 0; i < *(int*)((char*)p + 12); i++, e += 4) {
        if ((e[2] & 0x9000) == 0x1000 && pending) {
            if (pick) {
                pick--;
            } else {
                e[2] |= 0x8000;
                unsigned char info[4];
                short pos[2];
                info[0] = 9;
                info[1] = e[2] & 1;
                *(short*)(info + 2) = e[3] + player * 4;
                pos[0] = e[0] & 0xfff0;
                pos[1] = e[1] & 0xfff0;
                unsigned char packet[4];
                short location[2];
                *(int*)packet = *(int*)info;
                *(int*)location = *(int*)pos;
                *(int*)(lbl_802BB0FC + 0x7c) = *(int*)packet;
                *(int*)(lbl_802BB0FC + 0x80) = *(int*)location;
                *(int*)(lbl_802BB0FC + 0x4c) |= 2;
                pending = 0;
            }
        }
        e[2] &= ~0x1000;
    }
    return result;
}

extern short lbl_802FEDC8[2];
extern "C" int fn_80039E24(int* p, unsigned char player, int filter) {
    int result = 1;
    short* e = *(short**)p;
    int count = 0;
    if (filter) {
        for (int i = 0; i < p[3]; i++, e += 4) {
            if (e[0] >= 0x1000 && e[1] >= 0x3000 && e[0] < 0x1200 && e[1] < 0x3100) count++;
        }
        if (!count) result = 0;
    } else {
        count = p[3];
    }
    unsigned int seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
    count = (count * (seed & 0x7fff)) >> 15;
    e = *(short**)p;
    for (int i = 0; i < p[3]; i++, e += 4) {
        if (!filter || (e[0] >= 0x1000 && e[1] >= 0x3000 && e[0] < 0x1200 && e[1] < 0x3100)) {
            if (count) {
                count--;
            } else {
                player &= 0x7f;
                if (e[2] & 1) player |= 0x80;
                *(unsigned char*)(p + 1) = 25;
                ((short*)p)[3] = player;
                ((unsigned short*)p)[4] = e[0] & 0xfff0;
                ((unsigned short*)p)[5] = e[1] & 0xfff0;
                p[6] = 2;
                int y = ((unsigned short*)p)[5] - 0x2c00;
                int x = ((unsigned short*)p)[4] - 0xe00;
                lbl_802FEDC8[0] = x;
                lbl_802FEDC8[1] = y;
                lbl_802FEDDC |= 0x800;
                fn_8002F358(0x7e, 0);
                break;
            }
        }
    }
    return result;
}

extern "C" void fn_80039FBC(int* p) {
    volatile unsigned int tmp[2];
    unsigned int a;
    unsigned int b;
    unsigned int flags;
    if (p[6] != 0 && !(*(unsigned int*)(lbl_802BB0FC + 0x4c) & 2)) {
        p[6]--;
        flags = *(unsigned int*)(lbl_802BB0FC + 0x4c);
        a = p[1];
        *(unsigned int*)(lbl_802BB0FC + 0x7c) = a;
        flags |= 2;
        b = p[2];
        tmp[1] = a;
        tmp[0] = b;
        *(unsigned int*)(lbl_802BB0FC + 0x80) = b;
        *(unsigned int*)(lbl_802BB0FC + 0x4c) = flags;
    }
}

