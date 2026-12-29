// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80027638-0x80030740 (113 functions). split_file divides it into the game's real files.

struct Effect { short id; int arg; float size; short angle; };
struct WeightedItem {
    int weight;
    unsigned char id;
};
extern "C" int fn_8002B6D4(int, unsigned char);
extern "C" char lbl_802275B8[];
extern "C" int lbl_80227384[3];
extern "C" char lbl_802BB0FC[];
extern float lbl_802FFD10;
extern "C" char lbl_802BEE00[];
extern "C" void fn_8002E380(char*, int);
extern "C" void fn_80022DDC(void*);
struct S_8002EEEC {
    unsigned char a;
    unsigned short b;
};

struct S_Slot3C {
    int active;
    int unk_0x04[2];
    int unk_0x0C[2];
    union {
        int state;
        int unk_0x14[2];
    };
    int unk_0x1C, unk_0x20, unk_0x24, unk_0x28, unk_0x2C, unk_0x30;
    float unk_0x34;
    unsigned char unk_0x38, flag, unk_0x3A, unk_0x3B;
};

struct S_80029A54 {
    unsigned char unk_0x00[0x384];
    S_Slot3C slots[8];
};

extern "C" void fn_80057C38(void);
extern "C" int fn_80058740(int, void*);
extern "C" int fn_8005887C(void*);
extern "C" void NaviAudio_stopSe(int);
extern "C" int NaviAudio_getSeHandle(void);
extern "C" void fn_80058628(int, void*, int);
extern "C" void fn_80058654(int, void*, int, float);
extern "C" int fn_800218C4(void*);
extern "C" int lbl_802FEE28;
extern "C" char lbl_802BB0FC[];
extern "C" unsigned int lbl_8022797C[];
extern float lbl_802FFD10;
extern "C" unsigned char lbl_8022F534[];
extern "C" unsigned char lbl_802FBE3C[8];
extern "C" unsigned int lbl_802FEE30;
extern "C" int fn_8002B484(unsigned char* p, unsigned int a, unsigned char b);
extern "C" int fn_800294AC(int, int, int, int, int, int, int, float, unsigned char, unsigned char);
extern "C" void fn_80029A54(S_80029A54* self);
extern "C" void fn_8002E444(char* p, int idx);
extern "C" int lbl_802FEE08;
extern "C" unsigned int lbl_80227878[];
struct S_801F9280 {
    int v[7];
};
extern "C" struct S_801F9280 lbl_801F9280;
extern "C" unsigned int lbl_802FEDDC;
extern "C" unsigned int lbl_802FEDE0;
#pragma opt_common_subs off
extern "C" void fn_80027638(char* p, int flag) {
    extern Effect lbl_802BEBE8[][16];
    extern int lbl_802FEDD0[2];
    int i, j;
    *(int*)(p + 0x6dc) = 0;
    *(int*)(p + 0x6e0) = 0;
    *(int*)(p + 0x6e4) = lbl_80227384[0];
    *(int*)(p + 0x6e8) = lbl_80227384[1];
    *(int*)(p + 0x6ec) = lbl_80227384[2];
    *(int*)(p + 0x564) = 0;
    p[0xc60] = 0;
    p[0xc61] = 0;
    for (i = 0; i < 8; i++) *(int*)(p + 0x384 + i * 60) = 0;
    for (i = 0; i < 10; i++) {
        if (i != 0 || flag == 1) fn_8002E380(p, i);
    }
    for (i = 0; i < 3; i++) fn_80022DDC(p + 0x594 + i * 72);
    for (i = 0; i < 4; i++) {
        *(int*)(p + i * 4 + 0x6fc) = 0;
        *(int*)(p + i * 4 + 0x70c) = 1;
        *(int*)(p + i * 4 + 0x784) = 0;
        *(int*)(p + i * 4 + 0x7a4) = 0;
        *(int*)(p + i * 4 + 0x740) = 0;
        *(int*)(p + i * 4 + 0x750) = 0;
        *(int*)(p + i * 4 + 0x760) = 0;
        p[i * 8 + 0x840] = 0;
        p[i * 8 + 0x841] = 0;
        p[i * 8 + 0x842] = 0;
        p[i * 8 + 0x843] = 0;
        p[i * 8 + 0x844] = 0;
        p[i * 8 + 0x845] = 0;
        p[i * 8 + 0x846] = 0;
        p[i * 8 + 0x847] = 0;
    }
    for (i = 0; i < 9; i++) lbl_802BEE00[i] = i;
    for (i = 0; i < 5; i++) *(int*)(p + i * 4 + 0x71c) = 0;
    *(int*)(lbl_802BB0FC + 0x43c) = 0;
    *(int*)(lbl_802BB0FC + 0x448) = 0;
    *(int*)(lbl_802BB0FC + 0x460) = 0;
    for (int row = 0; row < 2; row++) {
        lbl_802FEDD0[row] = 0;
        for (j = 0; j < 16; j++) {
            Effect* e = &lbl_802BEBE8[row][j];
            e->id = 0;
            e->arg = 0;
            e->angle = 0;
            e->size = 0.0f;
        }
    }
}
#pragma opt_common_subs reset
extern "C" void fn_800278EC(char* p) {
    extern unsigned int g_naviRuleFlags;
    extern unsigned int lbl_802FEDDC;
    extern unsigned int lbl_802FEDE0;
    extern unsigned int lbl_802FEDE4;
    extern unsigned int lbl_802FEDEC;
    extern unsigned int lbl_802FEDF0;
    extern unsigned int lbl_802FEDF4;
    extern unsigned int lbl_802FEDFC;
    extern int lbl_802FEE04;
    extern int lbl_802FEE08;
    extern unsigned int lbl_802FEE0C;
    extern int lbl_802FEE10;
    extern unsigned int lbl_802FEE14;
    extern unsigned int lbl_802FEE18;
    extern unsigned int lbl_802FEE1C;
    extern unsigned int lbl_802FEE24;
    extern unsigned int lbl_802FEE2C;
    extern unsigned int lbl_802FEE30;
    extern unsigned int lbl_802FEE48;
    extern unsigned char lbl_802FEE35;
    extern unsigned char lbl_802FEE36;
    extern unsigned char lbl_802FEE37;
    extern unsigned char lbl_802FEE3C;
    extern unsigned char lbl_802FEE3D;
    extern unsigned char lbl_802FEE3E;
    extern unsigned char lbl_802FEE3F;
    extern unsigned char lbl_802FEE40;
    extern unsigned char lbl_802FEE41;
    extern unsigned char lbl_802FEE42;
    extern unsigned char lbl_802FEE43;
    extern unsigned char lbl_802FEE44;
    extern unsigned char lbl_802FEE45;

    *(int*)(p + 0x7c4) = -1;
    g_naviRuleFlags = 0;
    lbl_802FEDE4 = 6;
    lbl_802FEDEC = 0;
    lbl_802FEDF0 = 0;
    lbl_802FEDF4 = 0;
    lbl_802FEDFC = 0;
    lbl_802FEE04 = -1;
    lbl_802FEE08 = -1;
    lbl_802FEE0C = 0x27;
    lbl_802FEDDC = 0;
    lbl_802FEDE0 = 0;
    lbl_802FEE10 = 0x708;
    lbl_802FEE35 = 0;
    lbl_802FEE14 = 0x4b0;
    lbl_802FEE18 = 0;
    lbl_802FEE1C = 0;
    lbl_802FEE36 = 0;
    lbl_802FEE37 = 0;
    lbl_802FEE45 = 0;
    lbl_802FEE24 = 0;
    lbl_802FEE3C = 0;
    lbl_802FEE3D = 0;
    lbl_802FEE3E = 0;
    lbl_802FEE28 = 0;
    lbl_802FEE3F = 0;
    lbl_802FEE2C = 0;
    lbl_802FEE30 = 0;
    lbl_802FEE40 = 0;
    lbl_802FEE41 = 0;
    lbl_802FEE42 = 0xff;
    lbl_802FEE43 = 0;
    lbl_802FEE44 = 0;
    lbl_802FEE48 = 0;
    *(int*)(p + 0x7c8) = 0x100;
    *(int*)(p + 0x7cc) = 0x100;
    *(int*)(p + 0x7d0) = 0x100;
    *(int*)(p + 0x7d4) = 0x100;
}

extern "C" char lbl_80227390[];
extern "C" int lbl_80231518[];
extern "C" void fn_80029118(const char*, ...);
extern "C" void fn_80030AE4(void*);
extern "C" void fn_80031CDC(void*);
extern "C" void fn_800320DC(void*);
extern "C" void fn_8003267C(void*);
extern "C" void fn_800329CC(void*);
extern "C" void fn_80033718(void*);
extern "C" void fn_80035850(void*);
extern "C" void fn_80037880(void*);
extern "C" void fn_8003916C(void*);
extern "C" void fn_800399CC(void*);
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_800279A8(char* p, int* a, int* b, int frame, int flag) {
    extern unsigned char lbl_802B7CA0[];
    extern unsigned int g_naviRuleFlags, lbl_802FEDE4, lbl_802FEDEC;
    extern int lbl_802FEDF8, lbl_802FEE00;
    fn_80029118(p, lbl_80227390);
    
    *(char**)(lbl_802BB0FC + 0xf0) = p;
    *(int*)(lbl_802BB0FC + 0x50) = 0;
    *(int*)(lbl_802BB0FC + 0x58) = *(int*)(lbl_802BB0FC + 0x5c) = 0;
    *(int*)(lbl_802BB0FC + 0x54) = frame;
    *(int*)(lbl_802BB0FC + 0x3f4) = *(int*)(lbl_802BB0FC + 0x3f8) = -2;
    for (int i = 0; i < 10; ++i) {
        if (i || flag == 1) fn_8002E444(p, i);
    }
    fn_80027638(p, flag);
    *(int**)(p + 0x564) = a;
    *(int**)(p + 0x568) = b;
    p[0xc60] = 1;
    *(int*)(p + 0x6d8) = 0;
    *(int*)(p + 0x778) = -1;
    *(int*)(p + 0x780) = 0;
    p[0xc66] = p[0xc65] = p[0xc63] = p[0xc62] = 0;
    lbl_802FEDDC = 0;
    p[0xc67] = 0;
    for (int i = 0; i < 4; ++i) {
        ((int*)(p + 0x730))[i] = 0;
        ((int*)(p + 0x794))[i] = 0;
        ((int*)(p + 0x7b4))[i] = 0;
        ((unsigned char*)p)[0x828 + i] = 0xff;
        ((unsigned char*)p)[0x82c + i] = 0xff;
        ((unsigned char*)p)[0x834 + i] = 0xff;
        ((unsigned char*)p)[0x838 + i] = 0xff;
        ((unsigned char*)p)[0x83c + i] = 0xff;
    }
    g_naviRuleFlags = 0;
    lbl_802FEDE4 = 6;
    lbl_802FEDEC = 0;
    lbl_802FEDF8 = 0;
    lbl_802FEE00 = 0;
    int flags = *(int*)(lbl_802B7CA0 + 0x3f4);
    if (flags & 2) lbl_802FEDF8 = lbl_80231518[lbl_802B7CA0[0x1419]];
    if (flags & 0x20) {
        lbl_802FEE00 = 4;
        if (flags & 0x400) lbl_802FEE00 = 5;
    }
    fn_80030AE4(p);
    fn_80031CDC(p + 0x38);
    fn_800320DC(p + 0x64);
    fn_8003267C(p + 0x8C);
    fn_800329CC(p + 0xB4);
    fn_80033718(p + 0xE0);
    fn_80035850(p + 0x198);
    fn_80037880(p + 0x244);
    fn_8003916C(p + 0x30C);
    fn_800399CC(p + 0x364);
    if (*(int**)(p + 0x564)) {
        while (**(int**)(p + 0x564) < frame) {
            if ((*(int**)(p + 0x564))[1] == 3) {
                for (int i = 0; i < 10; ++i) fn_8002E444(p, i);
                fn_80027638(p, 1);
                break;
            }
            *(int**)(p + 0x564) += 7;
        }
    }
    if (*(int**)(p + 0x568)) {
        while (**(int**)(p + 0x568) < frame) {
            if ((*(int**)(p + 0x568))[1] == 3) {
                for (int i = 0; i < 10; ++i) fn_8002E444(p, i);
                fn_80027638(p, 1);
                break;
            }
            *(int**)(p + 0x568) += 7;
        }
    }
}
#pragma pop

extern "C" void fn_80027C98(void) {
    extern unsigned int lbl_802FEDDC;
    lbl_802FEDDC |= 0x4000;
}

extern "C" void fn_80027CA8(void) {
    extern unsigned int lbl_802FEDDC;
    lbl_802FEDDC &= 0xffffbfff;
}

extern "C" void fn_80027CB8(void) {
    extern unsigned char lbl_802FEE34;
    unsigned int flags;

    if (fn_800218C4(lbl_802BB0FC) == 0 || lbl_802FEE34 != 0) {
        flags = *(unsigned int*)(lbl_802BB0FC + 0x4c);
        *(unsigned int*)(lbl_802BB0FC + 0x4c) = flags & ~1;
        *(unsigned int*)(lbl_802BB0FC + 0x4c) = flags & ~3;
    }
    if ((*(unsigned int*)(lbl_802BB0FC + 0x4c) & 1) == 0) {
        *(int*)(lbl_802BB0FC + 0xf4) = 0;
    }
    if ((*(unsigned int*)(lbl_802BB0FC + 0x4c) & 2) == 0) {
        *(int*)(lbl_802BB0FC + 0x7c) = 0;
        *(int*)(lbl_802BB0FC + 0x80) = 0;
    }
}

extern "C" void fn_8002A410(unsigned char* p);

extern "C" void fn_80027D4C(unsigned char* p) {
    fn_8002A410(p);
}

extern "C" int fn_8002E0AC(void*, int, int, int, int, float, int, int);
extern "C" void fn_8002E010(char*, int, int, float);
extern "C" void fn_8002E3C4(char*, int);
extern "C" void fn_8002E1E4(char*, int, float);
extern "C" void fn_8002F3A0(void*, int, float);
extern int lbl_802FED58, lbl_802FED50;
extern unsigned char lbl_802B7CA0[];
extern int lbl_80231458[][12];
extern "C" int fn_80028E68(char* p, int idx) {
    extern void* g_naviVoiceScripts[];
    char* entry = p + idx * 0x3c;
    switch (*(int*)(entry + 0x398)) {
    case 1:
        fn_8002E0AC(p, 4, *(int*)(entry + 0x39c), *(int*)(entry + 0x3b0),
                    *(int*)(entry + 0x3b4), *(float*)(entry + 0x3b8), *(unsigned char*)(entry + 0x3bc), 1);
        break;
    case 2:
        fn_8002E0AC(p, 4, (int)g_naviVoiceScripts[*(int*)(entry + 0x39c)], *(int*)(entry + 0x3b0),
                    *(int*)(entry + 0x3b4), *(float*)(entry + 0x3b8), *(unsigned char*)(entry + 0x3bc), 1);
        break;
    case 12:
        if (lbl_802FED58) {
            lbl_802FED58--;
            lbl_802FED50++;
            break;
        }
        fn_8002E0AC(p, 4, (int)g_naviVoiceScripts[*(int*)(entry + 0x39c)], *(int*)(entry + 0x3b0),
                    *(int*)(entry + 0x3b4), *(float*)(entry + 0x3b8), *(unsigned char*)(entry + 0x3bc), 0);
        break;
    case 3:
        fn_8002E0AC(p, 6, *(int*)(entry + 0x39c), *(int*)(entry + 0x3b0),
                    *(int*)(entry + 0x3b4), *(float*)(entry + 0x3b8), *(unsigned char*)(entry + 0x3bc), 1);
        break;
    case 4:
        fn_8002E0AC(p, 6, (int)g_naviVoiceScripts[*(int*)(entry + 0x39c)], *(int*)(entry + 0x3b0),
                    *(int*)(entry + 0x3b4), *(float*)(entry + 0x3b8), *(unsigned char*)(entry + 0x3bc), 1);
        break;
    case 5:
        fn_8002E0AC(p, 8, (int)g_naviVoiceScripts[*(int*)(entry + 0x39c)], *(int*)(entry + 0x3b0),
                    *(int*)(entry + 0x3b4), *(float*)(entry + 0x3b8), *(unsigned char*)(entry + 0x3bc), 1);
        break;
    case 6:
        fn_8002E010(p, 0, *(int*)(entry + 0x39c), *(float*)(entry + 0x3b8));
        break;
    case 7:
        fn_8002E3C4(p, 0);
        break;
    case 8:
        fn_8002E010(p, 0, lbl_80231458[*(int*)(lbl_802BB0FC + 0x420)][lbl_802B7CA0[0x1419]], *(int*)(entry + 0x39c));
        break;
    case 9:
        fn_8002E1E4(p, 0, *(int*)(entry + 0x39c));
        break;
    case 10:
        fn_8002F3A0(*(void**)(entry + 0x39c), 0, *(float*)(entry + 0x3b8));
        break;
    case 11:
        fn_8002F3A0(*(void**)(entry + 0x39c), 0, *(float*)(entry + 0x3b8));
        break;
    }
    return 0;
}

extern "C" int fn_800290BC(unsigned char* p, int idx) {
    switch (((S_Slot3C*)(p + 0x384))[idx].state) {
    case 1:
    case 2:
        if (p[0x57e] != 0) {
            return 0;
        }
        break;
    case 3:
    case 4:
        if (p[0x586] != 0) {
            return 0;
        }
        break;
    }
    return 1;
}

extern "C" void fn_80029118(const char*, ...) {
}

extern "C" void fn_80029168(void*, const char*, ...) {
}

extern "C" void fn_800291B8(const char*, ...) {
}

extern "C" void fn_80029208(const char*, ...) {
}

extern "C" unsigned int lbl_802C5C78[];
extern "C" void fn_80029258(char* self) {
    int prev = *(int*)(lbl_802BB0FC + 0x54);
    int step = lbl_802C5C78[0] % 3 == 0 ? 16 : 17;

    *(int*)(lbl_802BB0FC + 0x54) = prev + step;
    *(int*)(self + 0x6d4) = *(int*)(lbl_802BB0FC + 0x54) % 1000;
    *(int*)(self + 0x6d0) = *(int*)(lbl_802BB0FC + 0x54) / 1000;
    *(int*)(self + 0x6cc) = *(int*)(self + 0x6d0) / 60;
    *(int*)(self + 0x6c8) = *(int*)(self + 0x6cc) / 60;
    *(int*)(self + 0x6c4) = *(int*)(self + 0x6c8) / 24;
    *(int*)(self + 0x6c0) = *(int*)(self + 0x6c4) / 30;
    *(int*)(self + 0x6bc) = *(int*)(self + 0x6c4) / 365;
    *(int*)(self + 0x6d0) %= 60;
    *(int*)(self + 0x6cc) %= 60;
    *(int*)(self + 0x6c8) %= 24;
    *(int*)(self + 0x6c4) %= 30;
    *(int*)(self + 0x6c0) = *(int*)(self + 0x6c0) % 12 + 1;

    *(int*)(lbl_802BB0FC + 0x58) = *(int*)(lbl_802BB0FC + 0x54) - *(int*)(lbl_802BB0FC + 0x50);
    if (*(int*)(lbl_802BB0FC + 0x58) < 0) {
        *(int*)(lbl_802BB0FC + 0x58) += 24 * 60 * 60 * 1000;
    }
    switch (*(unsigned char*)(self + 0xc61)) {
    case 0:
        *(int*)(lbl_802BB0FC + 0x60) = *(int*)(lbl_802BB0FC + 0x54) - *(int*)(lbl_802BB0FC + 0x5c);
        if (*(int*)(lbl_802BB0FC + 0x60) < 0) {
            *(int*)(lbl_802BB0FC + 0x60) += 24 * 60 * 60 * 1000;
        }
        break;
    case 1:
        *(int*)(lbl_802BB0FC + 0x5c) += *(int*)(lbl_802BB0FC + 0x54) - prev;
        break;
    }
}

extern "C" char lbl_80227524[];
extern "C" int fn_800294AC(int self, int entry, int c, int d, int e, int f, int g, float h, unsigned char i, unsigned char j) {
    S_80029A54* p = (S_80029A54*)self;
    int* src = (int*)entry;
    int n;
    for (n = 0; n < 8; n++) {
        if (p->slots[n].active == 0) {
            (*(int*)(self + 0x6dc))++;
            p->slots[n].active = *(int*)(self + 0x6dc);
            p->slots[n].unk_0x04[0] = src[0];
            p->slots[n].unk_0x04[1] = src[1];
            p->slots[n].unk_0x0C[0] = src[2];
            p->slots[n].unk_0x0C[1] = src[3];
            p->slots[n].unk_0x14[0] = src[4];
            p->slots[n].unk_0x14[1] = src[5];
            p->slots[n].unk_0x1C = src[6];
            p->slots[n].unk_0x20 = d;
            p->slots[n].unk_0x24 = e;
            p->slots[n].unk_0x28 = c;
            p->slots[n].unk_0x2C = f;
            p->slots[n].unk_0x30 = g;
            p->slots[n].unk_0x34 = h;
            p->slots[n].unk_0x38 = i;
            p->slots[n].flag = 0;
            p->slots[n].unk_0x3A = 0;
            if (src[1] != 0) {
                p->slots[n].unk_0x3A |= 1;
            }
            if (src[4] != 0) {
                p->slots[n].unk_0x3A |= 2;
            }
            if ((void*)d != 0) {
                p->slots[n].unk_0x3A |= 4;
            }
            if (j != 0) {
                if (p->slots[n].unk_0x0C[1] < 0) {
                    p->slots[n].unk_0x04[0] = *(int*)(lbl_802BB0FC + 0x58) - p->slots[n].unk_0x0C[1];
                } else {
                    p->slots[n].unk_0x04[0] = *(int*)(lbl_802BB0FC + 0x58);
                }
            } else {
                p->slots[n].unk_0x04[0] += *(int*)(lbl_802BB0FC + 0x5c) - *(int*)(lbl_802BB0FC + 0x50);
            }
            break;
        }
    }
    if (n == 8) {
        fn_80029168((void*)self, lbl_80227524, c);
        return 0;
    }
    return *(int*)(self + 0x6dc);
}

extern "C" struct S_801F9280 lbl_8022ED34[];
#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80029904(S_80029A54* p, int id, int force);
extern "C" void fn_8002964C(S_80029A54* self, int entry, int c, int d, int e, int f, int g, float h, unsigned char i, unsigned char j, unsigned char replace) {
    int kind = *(int*)(lbl_802BB0FC + 0x420);
    int found = 0;
    int n;
    for (n = 0; n < 8; n++) {
        if (self->slots[n].active != 0 && (self->slots[n].unk_0x1C == 2 || self->slots[n].unk_0x1C == 3 || self->slots[n].unk_0x1C == 4)) {
            fn_80029904(self, self->slots[n].active, 1);
            found = 1;
            n--;
        }
    }
    if (found != 0 && replace != 0) {
        fn_800294AC((int)self, (int)&lbl_8022ED34[kind], 0xf, 0, 0, 0, 0, 0.0f, 0, 1);
    }
    fn_800294AC((int)self, entry, c, d, e, f, g, h, i, j);
}
#pragma pop
extern "C" int fn_800294AC(int, int, int, int, int, int, int, float, unsigned char, unsigned char);
extern "C" int fn_80029794(int a, int b, int c) {
    if ((lbl_802FEDDC & 0x200) && *(int*)(b + 8) != 0x9e) {
        int s = *(int*)(b + 0x18);
        if (s == 2 || s == 4 || s == 0) {
            return 1;
        }
    }
    return fn_800294AC(a, b, c, 0, 0, *(int*)(b + 8), 0, 0.0f, 0, 0);
}

#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_80029810(int a, int x, int y, int z, int c, int d, int e, int g, float f, int h, unsigned char i, unsigned char j) {
    struct S_801F9280 tbl = lbl_801F9280;
    tbl.v[4] = x;
    tbl.v[5] = y;
    tbl.v[6] = z;
    return fn_800294AC(a, (int)&tbl, c, d, e, g, h, f, i, j);
}
#pragma pop
extern "C" unsigned char* fn_800298BC(unsigned char* self, int id) {
    int i;
    for (i = 0; i < 8; i++) {
        int v = *(int*)(self + i * 0x3c + 0x384);
        if (v != 0 && v == id) {
            return self + i * 0x3c + 0x384;
        }
    }
    return 0;
}

extern "C" int fn_80029904(S_80029A54* p, int id, int force) {
    typedef void (*SlotCallback)(S_80029A54*);
    for (int i = 0; i < 8; i++) {
        if (p->slots[i].active == id) {
            if (p->slots[i].flag == 1) {
                if (force == 0) {
                    return 0;
                }
                if ((SlotCallback)p->slots[i].unk_0x24 != 0) {
                    ((SlotCallback)p->slots[i].unk_0x24)(p);
                }
                switch (p->slots[i].state) {
                case 1:
                case 2:
                    fn_8002E444((char*)p, 4);
                    fn_8002E444((char*)p, 5);
                    break;
                case 3:
                case 4:
                    fn_8002E444((char*)p, 6);
                    fn_8002E444((char*)p, 7);
                    break;
                case 5:
                    fn_8002E444((char*)p, 8);
                    break;
                case 6:
                case 8:
                    fn_8002E444((char*)p, 0);
                    break;
                }
            }
            p->slots[i].active = 0;
            p->slots[i].flag = 0;
            fn_80029A54(p);
            return 1;
        }
    }
    return 0;
}

// S_Slot3C with its table entry (words 0x04-0x1C) as one struct, the way the original copies it.
struct S_EventSlot {
    int active;
    S_801F9280 entry;
    int unk_0x20, unk_0x24, unk_0x28, unk_0x2C, unk_0x30;
    float unk_0x34;
    unsigned char unk_0x38, flag, unk_0x3A, unk_0x3B;

    void copy(const S_EventSlot& other) {
        active = other.active;
        entry = other.entry;
        unk_0x20 = other.unk_0x20;
        unk_0x24 = other.unk_0x24;
        unk_0x28 = other.unk_0x28;
        unk_0x2C = other.unk_0x2C;
        unk_0x30 = other.unk_0x30;
        unk_0x34 = other.unk_0x34;
        unk_0x38 = other.unk_0x38;
        flag = other.flag;
        unk_0x3A = other.unk_0x3A;
        unk_0x3B = other.unk_0x3B;
    }
};

struct S_EventSlots {
    unsigned char unk_0x00[0x384];
    S_EventSlot slots[8];
};

extern "C" void fn_80029A54(S_80029A54* self_) {
    S_EventSlots* self = (S_EventSlots*)self_;
    for (int i = 0; i < 7; i++) {
        if (!self->slots[i].active) {
            for (int j = i + 1; j < 8; j++) {
                if (self->slots[j].active) {
                    self->slots[i].copy(self->slots[j]);
                    self->slots[j].active = 0;
                    self->slots[j].flag = 0;
                    break;
                }
            }
        }
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_8002A040(S_80029A54* self) {
    int found = 0;
    for (int n = 0; n < 8; n++) {
        if (self->slots[n].active != 0 && (self->slots[n].unk_0x1C == 2 || self->slots[n].unk_0x1C == 3 || self->slots[n].unk_0x1C == 4)) {
            fn_80029904(self, self->slots[n].active, 1);
            found = 1;
            n--;
        }
    }
    return found;
}
#pragma pop
extern "C" int fn_8002A2B8(unsigned char* p, int id) {
    int i;
    int j = 0;
    for (i = 0; i < 2; i++) {
        if (*(int*)(p + 0x384) != 0 && p[0x3bd] == 1 && *(int*)(p + 0x398) == id) {
            return 1;
        }
        if (*(int*)(p + 0x3c0) != 0 && p[0x3f9] == 1 && *(int*)(p + 0x3d4) == id) {
            return 1;
        }
        if (*(int*)(p + 0x3fc) != 0 && p[0x435] == 1 && *(int*)(p + 0x410) == id) {
            return 1;
        }
        if (*(int*)(p + 0x438) != 0 && p[0x471] == 1 && *(int*)(p + 0x44c) == id) {
            return 1;
        }
        p += 0xf0;
        j += 3;
    }
    return 0;
}

extern "C" void fn_8002A3CC(void* self_, void* node_, int a, int b);
extern "C" int fn_8002A388(unsigned char* self, int a, int b) {
    if (*(int*)(self + 0x6e8) != 0) {
        return 0;
    }
    fn_8002A3CC(self, self + 0x6e4, a, b);
    return 1;
}

extern "C" void fn_8002A3CC(void* self_, void* node_, int a, int b) {
    unsigned char* self = (unsigned char*)self_;
    unsigned char* next;
    unsigned int* node = (unsigned int*)node_;
    node[0] = a;
    node[1] = b;
    node[2] = 0;
    next = *(unsigned char**)(self + 0x6e0);
    if (next != 0) {
        self = next;
        while ((next = *(unsigned char**)(self + 0x8)) != 0) {
            self = next;
        }
        *(unsigned int**)(self + 0x8) = node;
        return;
    }
    *(unsigned int**)(self + 0x6e0) = node;
}

extern "C" int lbl_80227384[3];
extern "C" void fn_8002A4A4(unsigned char* p, int v);
extern "C" void fn_8002A410(unsigned char* p) {
    if ((*(unsigned int*)(lbl_802BB0FC + 0x4c) & 1) == 0) {
        int* obj = *(int**)(p + 0x6e0);
        if (obj != 0) {
            fn_8002A4A4(p, obj[0]);
            (*(int**)(p + 0x6e0))[1]--;
            obj = *(int**)(p + 0x6e0);
            if (obj[1] == 0) {
                *(int*)(p + 0x6e0) = obj[2];
                obj[0] = lbl_80227384[0];
                obj[1] = lbl_80227384[1];
                obj[2] = lbl_80227384[2];
            }
        }
    }
}

extern "C" int fn_8002A94C(unsigned char* self) {
    int i;
    unsigned char* p = self;
    for (i = 0; i < 8; i++, p += 0x3c) {
        if (*(int*)(p + 0x384) != 0 && p[0x3bd] == 1) {
            return 1;
        }
    }
    return 0;
}

#pragma use_lmw_stmw off
extern "C" unsigned char fn_8002B118(unsigned char* p, unsigned player, WeightedItem* list, WeightedItem* fallback, unsigned mask) {
    extern unsigned lbl_802FC710;
    WeightedItem choices[28];
    int allowed;
    WeightedItem* entry = list;
    int i;
    int count = 0, total = 0;
    for (i = 0; i < 27; i++, entry++) {
        int ok = 1;
        unsigned char id = entry->id;
        if (!id) break;
        switch (id) {
        case 20:
            if ((unsigned char)lbl_802BB0FC[0x1ea + (unsigned char)player * 0x4c] >= 9) ok = 0;
            break;
        case 14:
            if (*(unsigned*)(lbl_802BB0FC + 0x1d4 + (unsigned char)player * 0x4c) & 2) ok = 0;
            break;
        case 8:
            if (fn_8002B484(p, player, 9)) ok = 0;
            break;
        case 16:
            if (p[0xc67] & (1 << (unsigned char)player)) ok = 0;
            break;
        }
        if (ok && !(mask & (1 << id)) && !fn_8002B484(p, player, id) && entry->weight > 0) {
            total += entry->weight;
            choices[count].weight = total;
            choices[count].id = id;
            count++;
        }
    }
    choices[count].weight = 0;
    choices[count].id = 3;
    if (total != 0) {
        unsigned seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
        int roll = (total * (seed & 0x7fff)) >> 15;
        for (i = 0; i < count; i++) {
            if (roll < choices[i].weight) break;
        }
        return choices[i].id;
    }
    else if (fallback) {
        allowed = 1;
        switch (fallback->id) {
        case 9:
            if (((int*)(p + 0x740))[(unsigned char)player]) allowed = 0;
            break;
        case 10:
            if (((int*)(p + 0x750))[(unsigned char)player]) allowed = 0;
            break;
        case 13:
            if (p[0x838] == 13 || p[0x839] == 13 || p[0x83a] == 13 || p[0x83b] == 13) {
                p[0xc68] = 1;
                allowed = 0;
                fn_80029118((char*)p, lbl_802275B8);
            } else if (((unsigned char*)lbl_802BB0FC)[0xee] || p[0xc68] || fn_8002B6D4((int)p, 13) || (lbl_802FEDDC & 0x80)) {
                allowed = 0;
            }
            break;
        }
        if (allowed && !(mask & (1 << fallback->id)) && !fn_8002B484(p, player, fallback->id)) {
            unsigned seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
            if (fallback->weight > ((100 * (seed & 0x7fff)) >> 15)) {
                if (fallback->id == 13) p[0xc68] = 1;
                return fallback->id;
            }
        }
    }
    return list[0].id;
}
#pragma use_lmw_stmw reset

extern "C" int fn_8002B484(unsigned char* p, unsigned int a, unsigned char b) {
    unsigned char* base = (unsigned char*)lbl_802BB0FC + (unsigned char)a * 0x4c;
    p = base;
    for (int i = 0; i < 8; i++, p++) {
        if (b == p[0x1d8]) return 1;
    }
    if (b == 8) {
        return fn_8002B484(p, a, 9);
    }
    return 0;
}

extern "C" int fn_8002B620(unsigned char* self, unsigned char idx, unsigned char val) {
    int i;
    unsigned char* p = self + idx * 8;
    for (i = 0; i < 8; i++, p++) {
        if (p[0x840] == val) return 1;
    }
    return 0;
}

extern "C" int fn_8002B6D4(int a, unsigned char v) {
    int i;
    unsigned char* q;
    unsigned char* p = (unsigned char*)lbl_802BB0FC;
    for (i = 0; i < 4; i++) {
        if (v == p[0x1d8]) {
            return 1;
        }
        q = p + 1;
        if (v == p[0x1d9]) {
            return 1;
        }
        if (v == q[0x1d9]) {
            return 1;
        }
        q++;
        if (v == q[0x1d9]) {
            return 1;
        }
        q++;
        if (v == q[0x1d9]) {
            return 1;
        }
        q++;
        if (v == q[0x1d9]) {
            return 1;
        }
        q++;
        if (v == q[0x1d9]) {
            return 1;
        }
        q++;
        if (v == q[0x1d9]) {
            return 1;
        }
        p += 0x4c;
    }
    return 0;
}

extern "C" unsigned char fn_8002B7B0(unsigned char* self, unsigned char idx, int slot, unsigned char val) {
    if (val < 7 || val >= 0x14 || val == 0xe) {
        val = 0;
    }
    (self + idx * 8)[slot + 0x840] = (lbl_802BB0FC + idx * 0x4c)[slot + 0x1d8];
    (lbl_802BB0FC + idx * 0x4c)[slot + 0x1d8] = val;
    return val;
}

#pragma use_lmw_stmw off
extern "C" int fn_8002B808(unsigned char* p, unsigned int param) {
    unsigned char* q;
    unsigned char* t;
    int i;
    int n;
    int found;
    t = lbl_802FBE3C;
    q = t;
    found = 0;
    n = 5;
    if (lbl_802FEE30 & 0x8000) {
        n = 4;
    }
    for (i = 0; i < n; i++, q++) {
        if (fn_8002B484(p, param, *q) == 0) {
            found = 1;
            break;
        }
    }
    if (found != 0) {
        for (i = 0; i < n; i++, t++) {
            if ((p + 4)[(unsigned char)param + 0x834] == *t) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
#pragma use_lmw_stmw reset
extern "C" void fn_8002BC84(void) {
    extern unsigned int lbl_802FEDDC;
    lbl_802FEDDC &= 0xffffffef;
}

extern "C" void fn_8002C050(void) {
    extern unsigned int lbl_802FEDDC;
    lbl_802FEDDC |= 0x2000000;
}

extern "C" void fn_8002C060(void) {
    extern unsigned int lbl_802FEDDC;
    lbl_802FEDDC &= 0xfdffffff;
}

extern "C" void fn_8002C070(void) {
    extern unsigned int lbl_802FEDDC;
    lbl_802FEDDC |= 0x4000000;
}

extern "C" void fn_8002C080(void) {
    extern unsigned int lbl_802FEDDC;
    lbl_802FEDDC &= 0xfbffffff;
}

extern "C" void fn_8002EF5C(int, unsigned char, unsigned char, unsigned char, unsigned char, int, int);
extern "C" void fn_8002D250(int a, int b, int slot, unsigned char v, int e) {
    unsigned char buf[4] = {0, 0, 0, 0};
    buf[slot] = v;
    fn_8002EF5C(b, buf[0], buf[1], buf[2], buf[3], e, 0);
}

extern "C" void fn_8002D2A8(char* p) {
    lbl_802FEDE0 |= 0x800;
    if (*(unsigned char*)(lbl_802BB0FC + 0xee) != 0) {
        lbl_802FEDDC |= 0x2000;
    }
    *(int*)(p + 0x770) = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" void fn_8002D2EC(char* p) {
    lbl_802FEDE0 |= 0x800;
    lbl_802FEDDC |= 0x2000;
    *(int*)(p + 0x770) = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" void fn_8002D31C(char* p) {
    unsigned int flags;
    if (*(signed char*)(p + 0xc6e) == -1) {
        flags = lbl_802FEDE0 | 0x1000;
    } else {
        flags = lbl_802FEDE0 | 0x4000;
    }
    lbl_802FEDE0 = flags;
    *(int*)(p + 0x770) = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" void fn_8002D354(char* p) {
    lbl_802FEDE0 |= 0x1000;
    *(int*)(p + 0x770) = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" void fn_8002D378(char* p) {
    lbl_802FEDE0 |= 0x8000;
    *(int*)(p + 0x770) = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" void fn_8002D39C(char* p) {
    lbl_802FEDE0 |= 0x1000;
    *(int*)(p + 0x770) = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" void fn_8002D3C0(char* p) {
    lbl_802FEDE0 |= 0x2000;
    *(int*)(p + 0x770) = *(int*)(lbl_802BB0FC + 0x58) + 1000;
}

extern "C" void fn_8002D3E4(char* p) {
    lbl_802FEDE0 |= 0x2000;
    *(int*)(p + 0x770) = *(int*)(lbl_802BB0FC + 0x58);
}

extern "C" void fn_8002D404(void) {
    extern unsigned int lbl_802FEDDC;
    lbl_802FEDDC &= 0xfffffdff;
}

extern "C" int fn_8005C498(void);
extern "C" int fn_8005C4A0(void);
extern "C" void fn_80030418(int id, int mode);
extern "C" void fn_8002DD88(void) {
    extern char lbl_802BEF44[];
    extern unsigned int lbl_802FF194;
    int mode = *(int*)(lbl_802BB0FC + 0x420);
    if (fn_8005C498() >= *(short*)(lbl_802BEF44 + 0x108)) {
        *(unsigned int*)(lbl_802BB0FC + 0x444) |= 4;
        *(unsigned int*)(lbl_802BB0FC + 0x450) |= 4;
        *(unsigned int*)(lbl_802BB0FC + 0x45c) |= 4;
        *(unsigned int*)(lbl_802BB0FC + 0x468) |= 4;
        *(unsigned int*)(lbl_802BB0FC + 0x468) &= ~0x40;
        if (fn_8005C498() >= *(short*)(lbl_802BEF44 + 0x106)) {
            *(unsigned int*)(lbl_802BB0FC + 0x468) |= 0x40;
        }
    } else {
        *(unsigned int*)(lbl_802BB0FC + 0x444) &= ~4;
        *(unsigned int*)(lbl_802BB0FC + 0x450) &= ~4;
        *(unsigned int*)(lbl_802BB0FC + 0x45c) &= ~4;
        *(unsigned int*)(lbl_802BB0FC + 0x468) &= ~0x44;
    }
    if (fn_8005C4A0() >= *(short*)(lbl_802BEF44 + 0x10a)) {
        *(unsigned int*)(lbl_802BB0FC + 0x46c) |= 1;
        lbl_802FF194 |= 2;
    } else {
        *(unsigned int*)(lbl_802BB0FC + 0x46c) &= ~1;
        lbl_802FF194 &= ~2;
    }
    if (lbl_802FEDDC & 0x10000000) {
        if (!(lbl_802FEDDC & 0x100)) {
            switch (mode) {
            case 0:
                if (*(int*)(lbl_802BB0FC + 0x43c) == 0) {
                    fn_80030418(19, mode);
                }
                break;
            case 1:
                if (*(int*)(lbl_802BB0FC + 0x448) == 0) {
                    fn_80030418(19, mode);
                }
                break;
            case 2:
                break;
            case 3:
                if (*(int*)(lbl_802BB0FC + 0x460) == 0) {
                    fn_80030418(10, mode);
                }
                break;
            }
        }
    } else {
        switch (mode) {
        case 0:
            if (*(int*)(lbl_802BB0FC + 0x43c) == 19) {
                fn_80030418(0, mode);
            }
            break;
        case 1:
            if (*(int*)(lbl_802BB0FC + 0x448) == 19) {
                fn_80030418(0, mode);
            }
            break;
        case 2:
            break;
        case 3:
            if (*(int*)(lbl_802BB0FC + 0x460) == 10) {
                fn_80030418(0, mode);
            }
            break;
        }
    }
}

extern "C" void fn_8002E444(char* p, int idx);
extern "C" void fn_8002E010(char* p, int idx, int val, float f) {
    if (idx < 0 || idx >= 10) {
        return;
    }
    unsigned char* e = (unsigned char*)(p + idx * 4 + 0x56c);
    fn_8002E444(p, idx);
    if (idx == 0) {
        lbl_802FEE28 = val;
    }
    fn_80058654(idx + 1, (void*)val, 1, f);
    *(unsigned short*)e = val;
    e[2] = 2;
    e[3] = 1;
}

#pragma push
#pragma dont_inline on
extern "C" int fn_8002302C(void* speech, int mode);
extern "C" void NaviSpeech_start(void*, unsigned int, int, int, int, int, float);
#pragma push
#pragma use_lmw_stmw off
extern "C" int fn_8002E0AC(void* obj, int idx, int id, int a, int b, float f, int c, int reset) {
    
    void* speech;
    if (idx != 4 && idx != 6 && idx != 8) return -1;
    struct Slot { unsigned short id; char type, flag; };
    struct Work { char pad[0x56C]; Slot slots[10]; struct Entry { char data[0x48]; } entries[3]; };
    Slot* state = &((Work*)obj)->slots[idx];
    if ((unsigned char)reset) {
        fn_8002E444((char*)obj, idx);
        fn_8002E444((char*)obj, idx + 1);
    }
    int index;
    switch (idx) {
    case 6: index = 1; break;
    case 8: index = 2; break;
    default: index = 0; break;
    }
    speech = &((Work*)obj)->entries[index];
    NaviSpeech_start(speech, id, idx + 1, a, b, c, f);
    fn_8002302C(speech, 1);
    if ((unsigned)id < 0x152B) state->id = id;
    else state->id = *(unsigned int*)id;
    state->type = 3;
    state->flag = 1;
    return idx + 1;
}
#pragma pop
#pragma pop

extern "C" void fn_8002E1E4(char* p, int idx, float f) {
    if (idx < 0 || idx >= 10) {
        return;
    }
    unsigned char* e = (unsigned char*)(p + idx * 4 + 0x56c);
    fn_8002E444(p, idx);
    fn_80058654(idx + 1, (void*)*(unsigned short*)e, 1, f);
    e[2] = 2;
    e[3] = 1;
}

extern "C" int fn_8002302C(void*, int);
extern "C" void fn_8002E264(char* p) {
    for (int i = 0; i < 10; i++) {
        struct Entry { char data[0x48]; };
        struct Work { char pad[0x594]; Entry entries[3]; };
        unsigned int state = ((unsigned char*)p)[0x56e + i * 4];
        int id = i + 1;
        if (state == 3) {
            if (i == 4 || i == 6 || i == 8) {
                int index;
                switch (i) {
                case 6: index = 1; break;
                case 8: index = 2; break;
                default: index = 0; break;
                }
                if (fn_8002302C(&((Work*)p)->entries[index], 1)) {
                    fn_8002E444(p, i);
                    if (index != 2) fn_8002E444(p, i + 1);
                }
            }
        } else if (state && !fn_80058740(id, 0)) {
            fn_8002E444(p, i);
        }
    }
}

extern "C" void fn_8002E380(char* p, int idx) {
    if (idx == 0) {
        lbl_802FEE28 = 0;
    }
    if (idx < 0 || idx >= 10) {
        return;
    }
    unsigned char* e = (unsigned char*)(p + idx * 4);
    *(unsigned short*)(e + 0x56c) = 0;
    e[0x56e] = 0;
    e[0x56f] = 1;
}

extern "C" void fn_8005869C(int, int);
extern "C" void fn_8002E3C4(char* p, int idx) {
    extern int lbl_802FEE28;
    if (idx == 0) {
        lbl_802FEE28 = 0;
    }
    if (idx < 0 || idx >= 10) {
        return;
    }
    unsigned char* e = (unsigned char*)(p + idx * 4 + 0x56c);
    int n = idx + 1;
    if (e[2] == 2) {
        fn_8005869C(n, 3);
        e[2] = 1;
        e[3] = 3;
    }
}

extern "C" void fn_8002E55C(unsigned char* obj) {
    if (lbl_802FEE28 != 0 && fn_80058740(1, (void*)lbl_802FEE28) == 0 &&
        fn_8005887C((void*)lbl_802FEE28) == 1000000) {
        int p = lbl_802FEE28;
        if (obj[0x56e] == 3) {
            NaviAudio_stopSe(1);
            NaviAudio_stopSe(2);
        } else if (obj[0x56e] != 0) {
            NaviAudio_stopSe(1);
        }
        float f;
        lbl_802FEE28 = 0;
        f = lbl_802FFD10;
        *(unsigned short*)(obj + 0x56c) = 0;
        obj[0x56e] = 0;
        obj[0x56f] = 1;
        lbl_802FEE28 = p;
        fn_80058654(1, (void*)p, 1, f);
        *(unsigned short*)(obj + 0x56c) = (unsigned short)p;
        obj[0x56e] = 2;
        obj[0x56f] = 1;
    }
}

struct S_8002EF20 {
    unsigned char a;
    unsigned char c;
    unsigned short d;
};

extern "C" void fn_8002EEEC(unsigned char a, unsigned short b) {
    S_8002EEEC s;
    S_8002EEEC t;
    s.a = a;
    s.b = b;
    *(int*)(lbl_802BB0FC + 0x4c) |= 2;
    t = s;
    *(S_8002EEEC*)(lbl_802BB0FC + 0x7c) = t;
}

extern "C" void fn_8002EF20(unsigned char a, int b, unsigned char c, unsigned short d) {
    S_8002EF20 s;
    S_8002EF20 t;
    char* p = lbl_802BB0FC;
    s.a = a;
    s.c = c;
    s.d = d;
    *(int*)(p + 0x80) = b;
    *(int*)&t = *(int*)&s;
    *(int*)(p + 0x7c) = *(int*)&t;
    *(int*)(p + 0x4c) |= 2;
}

extern "C" int fn_80021994();
#pragma push
#pragma use_lmw_stmw off
extern "C" void fn_8002EF5C(int type, unsigned char a, unsigned char b, unsigned char c, unsigned char d, int mode, int value) {
    extern char lbl_8022784C[];
    union Header { struct { unsigned char type, mode; short value; } fields; unsigned int word; } header;
    union Data { unsigned char bytes[4]; unsigned int word; } data;
    if (((unsigned char*)lbl_802BB0FC)[0xEE] && (unsigned char)type == 8) {
        int idx = fn_80021994();
        unsigned char v;
        if (a && idx == 0) { v = a; type = 31; }
        else if (b && idx == 1) { v = b; type = 31; }
        else if (c && idx == 2) { v = c; type = 31; }
        else if (d && idx == 3) { v = d; type = 31; }
        if ((unsigned char)type == 31) {
            a = b = c = d = v;
            fn_800291B8(lbl_8022784C);
        }
    }
    {
    header.fields.type = type;
    header.fields.mode = mode;
    header.fields.value = value;
    data.bytes[0] = a;
    data.bytes[1] = b;
    data.bytes[2] = c;
    data.bytes[3] = d;
    Header h = header;
    *(unsigned int*)(lbl_802BB0FC + 0x7C) = h.word;
    Data params = data;
    *(unsigned int*)(lbl_802BB0FC + 0x80) = params.word;
    *(unsigned int*)(lbl_802BB0FC + 0x4C) |= 2;
    }
}
#pragma pop

extern "C" int fn_8002E0AC(void* obj, int a, int b, int c, int d, float g, int e, int f);
extern "C" void NaviAudio_stopSe(int);
extern "C" void* fn_80024BC8(void);
extern "C" int fn_8002F0A8(int param_1) {
    extern float lbl_802FFD10;
    void* obj = *(void**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        return fn_8002E0AC(obj, 4, param_1, 0, 0, lbl_802FFD10, 0, 1);
    }
    return -1;
}

extern "C" int fn_8002F100(int param_1, int param_2) {
    extern void* g_naviVoiceScripts[];
    extern float lbl_802FFD10;
    void* obj = *(void**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        return fn_8002E0AC(obj, 4, (int)g_naviVoiceScripts[param_1], param_2, 0, lbl_802FFD10, 0, 1);
    }
    return -1;
}

extern "C" int fn_8002F168(void) {
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    if (obj != 0 && obj[0x57e] != 0) {
        return 1;
    }
    return 0;
}

extern "C" void* fn_8002F198(void) {
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    void* ret = &lbl_802BB0FC;
    if (obj != 0) {
        if (obj[0x57e] == 3) {
            NaviAudio_stopSe(5);
            NaviAudio_stopSe(6);
        } else if (obj[0x57e] != 0) {
            NaviAudio_stopSe(5);
        }
        *(unsigned short*)(obj + 0x57c) = 0;
        ret = obj + 0x594;
        obj[0x57e] = 0;
        obj[0x57f] = 1;
        if (*(void**)(obj + 0x598) != 0) {
            ret = fn_80024BC8();
        }
    }
    return ret;
}

extern "C" void NaviAudio_startSePanPitch(int, void*, int, int, int, float);
extern "C" void fn_8002F228(void* p) {
    extern float lbl_802FFD10;
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        if (obj[0x56e] == 3) {
            NaviAudio_stopSe(1);
            NaviAudio_stopSe(2);
        } else if (obj[0x56e] != 0) {
            NaviAudio_stopSe(1);
        }
        lbl_802FEE28 = 0;
        *(unsigned short*)(obj + 0x56c) = 0;
        obj[0x56e] = 0;
        obj[0x56f] = 1;
        lbl_802FEE28 = (int)p;
        fn_80058654(1, p, 1, lbl_802FFD10);
        *(unsigned short*)(obj + 0x56c) = (unsigned short)(int)p;
        obj[0x56e] = 2;
        obj[0x56f] = 1;
    }
}

extern "C" void fn_8002F2E0(void* p) {
    fn_80058740(1, p);
}

extern "C" void fn_8002F308(void) {
    fn_80057C38();
    lbl_802FEE28 = 0;
}

extern "C" void fn_80057B9C(void);
extern "C" void fn_8002F330(void) {
    fn_80057B9C();
    lbl_802FEE28 = 0;
}

extern "C" void fn_8002F358(void* p, int off) {
    int r = NaviAudio_getSeHandle();
    r = off + r;
    fn_80058628(r, p, 1);
}

extern "C" void fn_8002F3A0(void* p, int off, float f) {
    fn_80058654(off + NaviAudio_getSeHandle(), p, 1, f);
}

extern "C" void fn_8002F3F8(void* p, int off, int v) {
    extern float lbl_802FFD10;
    NaviAudio_startSePanPitch(off + NaviAudio_getSeHandle(), p, 1, v, -1, lbl_802FFD10);
}

extern "C" void dNavi_startSe(void* p, int off) {
    int r = NaviAudio_getSeHandle();
    r = off + r;
    fn_80058628(r, p, 1);
}

extern "C" void fn_8002F4A0(void* p, int idx) {
    extern float lbl_802FFD10;
    extern void* lbl_80227868[];
    NaviAudio_startSePanPitch(idx + NaviAudio_getSeHandle(), p, 1, (int)lbl_80227868[idx], -1, lbl_802FFD10);
}

extern "C" void fn_8002F500(void* p) {
    if ((lbl_802FEDDC & 0x200) == 0) {
        fn_80058628(NaviAudio_getSeHandle(), p, 1);
    }
}

#pragma push
#pragma use_lmw_stmw off
extern "C" void dNavi_startStreamVoice(int voice) {
    extern unsigned int lbl_802FC710;
    extern int lbl_802FEE04;
    extern int lbl_802FEE10;
    extern char lbl_802BEF44[];
    extern char lbl_8022FA94[];
    extern int lbl_802300B4[];
    S_80029A54* obj;
    lbl_802FC710 = lbl_802FC710 * 0x19660d + 0x3c6ef35f;
    lbl_802FEE10 = (int)(60.0f * *(float*)(lbl_802BEF44 + 0xf8)) + (((unsigned int)(int)(60.0f * *(float*)(lbl_802BEF44 + 0xfc)) * (lbl_802FC710 & 0x7fff)) >> 15);
    obj = *(S_80029A54**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        fn_8002A040(obj);
        int kind = 1;
        int line = *(int*)(lbl_8022FA94 + voice * 16 + *(int*)(lbl_802BB0FC + 0x420) * 4);
        if (line < 0) {
            kind = 2;
            line = -line;
        }
        lbl_802FEE04 = fn_80029810((int)obj, kind, line, lbl_802300B4[voice], 0xe, 0, 0, 0, 0.0f, 0, 0, 1);
    }
}
#pragma pop
extern "C" void* dNavi_getPlayingVoice(void) {
    extern int lbl_802FEE04;
    int i;
    unsigned char* p;
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    if (obj != 0 && lbl_802FEE04 > 0) {
        p = obj;
        i = 0;
        for (i = 0; i < 8; i++) {
            int id = *(int*)(p + 0x384);
            if (id != 0 && id == lbl_802FEE04) {
                return obj + 0x384 + i * 0x3c;
            }
            p += 0x3c;
        }
        return 0;
    }
    return 0;
}

extern "C" void fn_80058A28(int);
extern "C" void fn_8002F72C(void) {
    extern unsigned int lbl_801F929C[];
    unsigned int buf[8];
    unsigned int i;
    for (i = 0; i < 8; i++) {
        buf[i] = lbl_801F929C[i];
    }
    for (i = 0; i < 8; i++) {
        fn_80058A28(buf[i]);
    }
}

extern "C" void fn_8002F7C0(int param_1) {
    extern float lbl_802FFD14;
    extern unsigned int lbl_802FC710;
    extern int lbl_802FEE10;
    extern char lbl_802BEF44[];
    extern char lbl_8023023C[];
    unsigned int seed = lbl_802FC710 * 0x19660d + 0x3c6ef35f;
    int x = (int)(lbl_802FFD14 * *(float*)(lbl_802BEF44 + 0xfc));
    int y = (int)(lbl_802FFD14 * *(float*)(lbl_802BEF44 + 0xf8));
    unsigned int r = seed & 0x7fff;
    int v;
    lbl_802FC710 = seed;
    lbl_802FEE10 = y + (int)(((unsigned int)x * r) >> 15);
    v = *(int*)(lbl_8023023C + param_1 * 16 + *(int*)(lbl_802BB0FC + 0x420) * 4);
    if (v > 0) {
        fn_8002F0A8(v);
    } else {
        fn_8002F100(-v, 0);
    }
}

extern "C" int fn_8002F87C(void) {
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    if (obj != 0 && obj[0x57e] != 0) {
        return 1;
    }
    return 0;
}

extern "C" int fn_8002F8AC(int p, int a, unsigned char b, unsigned char c, unsigned char d) {
    if (p == 0) {
        p = (a << 24) + (b << 16) + (c << 8) + d;
    }
    return p;
}

extern "C" void fn_8002F8D4(int param_1) {
    unsigned int uVar1;
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    float f;
    if (obj != 0 && lbl_802FEE08 != param_1) {
        uVar1 = lbl_80227878[param_1];
        if (obj[0x56e] == 3) {
            NaviAudio_stopSe(1);
            NaviAudio_stopSe(2);
        } else if (obj[0x56e] != 0) {
            NaviAudio_stopSe(1);
        }
        lbl_802FEE28 = 0;
        f = *(float*)&lbl_802FFD10;
        *(unsigned short*)(obj + 0x56c) = 0;
        obj[0x56e] = 0;
        obj[0x56f] = 1;
        lbl_802FEE28 = uVar1;
        fn_80058654(1, (void*)uVar1, 1, f);
        *(unsigned short*)(obj + 0x56c) = uVar1;
        obj[0x56e] = 2;
        obj[0x56f] = 1;
        lbl_802FEE08 = param_1;
    }
}

extern "C" void fn_8002F9B4(void) {
    extern int lbl_802FEE08;
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        lbl_802FEE28 = 0;
        if (obj[0x56e] == 2) {
            fn_8005869C(1, 3);
            obj[0x56e] = 1;
            obj[0x56f] = 3;
        }
        lbl_802FEE08 = -1;
    }
}

extern "C" void fn_80030418(int, int);
extern "C" void fn_8002FA24(int idx) {
    extern int lbl_80227888[];
    fn_80030418(lbl_80227888[idx], idx);
    if (idx == 3) {
        *(unsigned int*)(lbl_802BB0FC + 0x468) |= 0x100;
    }
}

#pragma dont_inline on
extern "C" void fn_8002FA80(int a, int b, int c, int d) {
    extern int lbl_80227898[];
    fn_8002F100(lbl_80227898[*(int*)(lbl_802BB0FC + 0x420)], (a << 24) + (b << 16) + (c << 8) + d);
}

extern "C" int fn_80021994(void);
extern "C" void fn_8002FAD4(int a) {
    extern void* g_naviVoiceScripts[];
    extern int lbl_802278A8[];
    extern float lbl_802FFD10;
    int v = a << 24;
    void* obj = *(void**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        int r = fn_80021994();
        fn_8002E0AC(obj, 4, (int)g_naviVoiceScripts[lbl_802278A8[*(int*)(lbl_802BB0FC + 0x420)]], v, r, lbl_802FFD10, 0, 1);
    }
}

extern "C" void fn_8002FB68(int param_1, int param_2) {
    extern char lbl_8023061C[];
    fn_8002F0A8(*(int*)(lbl_8023061C + param_1 * 0x50 + param_2 * 16 + *(int*)(lbl_802BB0FC + 0x420) * 4));
}

extern unsigned lbl_802FC710;
extern unsigned lbl_802C5C78[];
extern "C" void fn_8002FBB4(unsigned char* table, unsigned char count, unsigned char start) {
    int i;
    for (i = 0; i < count; i++) {
        table[i] = i + start;
    }
    for (i = 0; i < (lbl_802C5C78[0] & 0xfff) + 100; i++) {
        unsigned int seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
        unsigned int index = (count - 1) * (seed & 0x7fff) >> 15;
        unsigned char* p = table + index;
        unsigned char temp = p[0];
        p[0] = p[1];
        p[1] = temp;
    }
}

extern "C" void fn_8002FCE8(unsigned char* table, unsigned char* work, unsigned char count, unsigned char start) {
    int i, j;
    for (i = 0; i < count; i++) {
        table[i] = work[i] = i;
    }
    for (i = 0; i < count; i++) {
        int remaining = count - i;
        unsigned int seed = lbl_802FC710 = lbl_802FC710 * 1664525 + 1013904223;
        int index = remaining * (seed & 0x7fff) >> 15;
        for (j = 0; j < count; j++) {
            if (work[j] < count) {
                if (index) {
                    index--;
                } else {
                    table[i] = work[j];
                    work[j] = 0xff;
                    break;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        table[i] += start;
    }
}

extern "C" void fn_800300C0(int id, unsigned int flags, int val, int idx, float f);
extern "C" void fn_8002FF34(int a, unsigned int b, unsigned int c, int d) {
    extern short lbl_802278B8[];
    extern float lbl_802FFD30;
    fn_800300C0(0x18, ((d << 16) + (b & 0xf)) | 0x70, lbl_802278B8[c & 0x1f], 0, lbl_802FFD30);
}

extern "C" void fn_80115D38(void*, short, short, short);
extern "C" void fn_80017FEC(int, int, void*, void*, void*, int, int);
extern "C" void fn_8002FF80(void* pos, int idx, float scale) {

    extern Effect lbl_802BEBE8[][16];
    extern int lbl_802FEDD0[2];
    extern void* lbl_802278F8[];
    float size[3];
    short rot[3];
    fn_80115D38(rot, 0, 0, 0);
    int i;
    Effect* row = lbl_802BEBE8[idx];
    for (i = 0; i < 16; ++i) {
        if (row[i].id) {
            Effect* e = (Effect*)((char*)lbl_802BEBE8 + idx * 256 + i * 16);
            rot[1] = e->angle;
            size[2] = size[1] = size[0] = scale * e->size;
            fn_80017FEC(row[i].id, e->arg, pos, rot, size, -1, 0);
            row[i].id = 0;
            break;
        }
    }
    if (lbl_802FEDD0[idx]) {
        void* se = lbl_802278F8[lbl_802FEDD0[idx]];
        fn_80058628(NaviAudio_getSeHandle(), se, 1);
        lbl_802FEDD0[idx] = 0;
    }
}

extern "C" void fn_80030250(int param_1) {
    switch (*(int*)(lbl_802BB0FC + 0x420)) {
    case 1:
        *(unsigned int*)(lbl_802BB0FC + 0x450) |= lbl_8022797C[param_1 * 4 + 1];
        return;
    case 3:
        *(unsigned int*)(lbl_802BB0FC + 0x468) |= lbl_8022797C[param_1 * 4 + 3];
        return;
    case 2:
    default:
        *(unsigned int*)(lbl_802BB0FC + 0x444) |= lbl_8022797C[param_1 * 4];
        return;
    }
}

extern "C" void fn_800302F0(int param_1) {
    switch (*(int*)(lbl_802BB0FC + 0x420)) {
    case 1:
        *(unsigned int*)(lbl_802BB0FC + 0x450) &= ~lbl_8022797C[param_1 * 4 + 1];
        return;
    case 3:
        *(unsigned int*)(lbl_802BB0FC + 0x468) &= ~lbl_8022797C[param_1 * 4 + 3];
        return;
    case 2:
    default:
        *(unsigned int*)(lbl_802BB0FC + 0x444) &= ~lbl_8022797C[param_1 * 4];
        return;
    }
}

extern unsigned char lbl_802313EC[];
extern "C" int fn_80030390(unsigned char c) {
    int i;
    for (i = 0; i < 12; i++) {
        if (lbl_802313EC[i] == c) {
            return i;
        }
    }
    return 0;
}

extern "C" void fn_80030418(int value, int index) {
    unsigned int id = value & 0xffff;
    switch (index) {
    case 0: {
        unsigned int* entry = (unsigned int*)(lbl_802BB0FC + 0x43c);
        if (!(entry[2] & 2)) {
            if (value < 0) entry[0] = 0;
            else entry[0] = id;
        }
        break;
    }
    case 1: {
        unsigned int* entry = (unsigned int*)(lbl_802BB0FC + 0x448);
        if (!(entry[2] & 2)) {
            if (value < 0) entry[0] = 0;
            else entry[0] = id;
        }
        break;
    }
    case 2: {
        unsigned int* entry = (unsigned int*)(lbl_802BB0FC + 0x454);
        if (!(entry[2] & 2)) {
            if (value >= 0) entry[0] = id;
            if (value & 0x20000) entry[2] |= 0x40;
        }
        break;
    }
    case 3: {
        unsigned int* entry = (unsigned int*)(lbl_802BB0FC + 0x460);
        if (!(entry[2] & 2)) {
            if (value < 0) entry[0] = 0;
            else entry[0] = id;
            if (value & 0x10000) entry[2] |= 0x100;
            if (value & 0x20000) entry[2] |= 0x200;
        }
        break;
    }
    }
}

extern "C" void fn_80030534(void* node_, int a, int b) {
    unsigned char* self = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    unsigned char* p;
    unsigned int* node = (unsigned int*)node_;
    if (self == 0) {
        return;
    }
    node[0] = a;
    node[1] = b;
    node[2] = 0;
    p = *(unsigned char**)(self + 0x6e0);
    if (p != 0) {
        while (*(unsigned char**)(p + 0x8) != 0) {
            p = *(unsigned char**)(p + 0x8);
        }
        *(unsigned int**)(p + 0x8) = node;
        return;
    }
    *(unsigned int**)(self + 0x6e0) = node;
}

extern "C" unsigned char* fn_800298BC(unsigned char* self, int id);
extern "C" int fn_80030588(int param_1) {
    unsigned char* obj;
    unsigned char* p;
    int i;
    int k;
    int id;
    int v;

    if (param_1 != 0 && (lbl_802FEDDC & 0x6004000) != 0) {
        return 1;
    }
    obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    if (obj == 0) {
        return 0;
    }
    for (k = 0; k < 3; k++) {
        id = *(int*)(obj + k * 4 + 0x71c);
        p = 0;
        for (i = 0; i < 8; i++) {
            v = *(int*)(obj + i * 0x3c + 0x384);
            if (v != 0 && v == id) {
                p = obj + i * 0x3c + 0x384;
                break;
            }
        }
        if (p != 0) {
            return 1;
        }
    }
    return 0;
}

extern "C" int fn_80030638(int param_1) {
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        return (int)(signed char)obj[param_1 + 0xc69];
    }
    return 0;
}

#pragma dont_inline reset
extern "C" void fn_80030664(void) {}

extern "C" int fn_80030668(int param_1) {
    void* obj = *(void**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        return fn_800294AC((int)obj, (int)(lbl_8022F534 + *(int*)(lbl_802BB0FC + 0x420) * 0x1c), 0xf, 0, 0, param_1, 0, 0, lbl_802FFD10, 1);
    }
    return 0;
}

extern "C" unsigned char* fn_800306DC(int param_1) {
    int i;
    unsigned char* p;
    unsigned char* obj = *(unsigned char**)(lbl_802BB0FC + 0xf0);
    if (obj != 0) {
        p = obj;
        for (i = 0; i < 8; i++) {
            int v = *(int*)(p + 0x384);
            if (v != 0 && v == param_1) {
                return obj + i * 0x3c + 0x384;
            }
            p += 0x3c;
        }
        return 0;
    }
    return 0;
}

