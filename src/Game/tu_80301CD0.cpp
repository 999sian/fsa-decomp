// TU 0x80301cd0-0x803099fc.
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/esd/types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "JSystem/JKernel/JKRFileLoader.h"
// Each string literal is its own .rodata object here (they're 4-byte aligned in the original).
#pragma pool_strings off
extern "C" u8 fn_8022F5B0(s32);
extern "C" void fn_803085A4(s32,s32);

// ---- Per-player game state (indexed by fn_8022F340(), the player slot) ----
extern "C" s32 fn_8022F340();
extern "C" s32 fn_8030AAF4(s32 i);
extern "C" u8 fn_8030A308(void* pad, s32 i);
extern "C" s32 fn_8022EA0C(s32);
extern "C" s32 fn_8023DE58(s32);
extern "C" u32 fn_8023D9B0(void*, s32);
extern "C" u8 fn_8023D4F8(void*, s32);
extern void* lbl_8053AD30;
extern u8 lbl_80471208[];
extern u8* lbl_8053AB10;
extern "C" void fn_802F86CC(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* prm);
extern "C" void PSMTXScale(f32 m[3][4], f32 xS, f32 yS, f32 zS);
extern "C" double sin(double);
extern "C" double cos(double);
static inline f32 sobSin(f32 x) { return sin(x); }
static inline f32 sobCos(f32 x) { return cos(x); }
static inline void sobRotMtx(f32 m[3][4], f32 ax, f32 ay, f32 az, f32 s = 1.0f) {
    f32 cx;
    f32 sx = sobSin(ax);
    f32 sy = sobSin(ay);
    f32 sz = sobSin(az);
    cx = sobCos(ax);
    f32 cy = sobCos(ay);
    f32 cz = sobCos(az);
    f32 cc = cx * cz;
    f32 ss = sx * sy;
    f32 cs = cx * sz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (ss * cz - cs);
    m[1][1] = s * (ss * sz + cc);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cc * sy + sx * sz);
    m[1][2] = s * (cs * sy - sx * cz);
    m[2][2] = s * (cx * cy);
}
extern u8 lbl_8053ACD4[4];
extern u8 lbl_8053ACE0[4];
extern u8 lbl_8053ACE8[4];
extern u8 lbl_8053ACEC[4];
extern u8 lbl_8053ACF0[4];
extern u8 lbl_8053ACF4[4];
extern u8 lbl_8053ACF8[4];
extern u8 lbl_8053ACFC[4];
struct Game_80301CD0;
extern Game_80301CD0* lbl_8053AAF8;
extern "C" void* fn_802D6A9C(void);
extern "C" u8 fn_802D7804(void* mgr, u32 id, u32 flags);
extern "C" u8 fn_8037F1E4(s32);
extern "C" s32 fn_8037EE8C(s32);
extern "C" u8 fn_80379F84(void*);
extern "C" s32 fn_80237060(s32);
extern "C" u8 fn_802351D8(s32);
extern "C" u8 fn_802DEBF8(void);
extern "C" u8 fn_802DEBA0(void);
extern "C" s32 fn_8023BC38(s32);
extern "C" s32 fn_80236768(s32);
extern "C" s32 fn_80236630(s32);
extern "C" s32 fn_802366CC(s32);
extern u8 lbl_8053AD08;
extern u8 lbl_8053ACD0;
extern u8 lbl_8053ACD8[4];
extern u8 lbl_8053ACDC[4];
extern void* lbl_8053AAF0;
extern void* lbl_8053AEC8;
extern void* lbl_8053AD68;
extern u8 lbl_80529DEC[];
extern u8 lbl_80506DE8[];
extern u8 lbl_8053ACF8[4];
struct Elem28_80301CD0 {
    Elem28_80301CD0();
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    f32 f10;
    f32 f14;
    u8 pad18[4];
    s32 f1c;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 pad26[2];
};

// This TU's .bss (0x804DBC18-0x805076E8), in retail order.
static u8 lbl_804DBC18[0x20000];
static u8 lbl_804FBC18[0x8E00];
static int lbl_80504A18[4];
static int lbl_80504A28[4];
static Elem28_80301CD0 lbl_80504A38[4][16];
static Elem28_80301CD0 lbl_80505438[4][40];
static u32 lbl_80506D38[4];
static u8 lbl_80506D48[0x10];
static u8 lbl_80506D58[0x10];
static u8 lbl_80506D68[0x10];
static f32 lbl_80506D78[4];
static u8 lbl_80506D88[0x10];
static u8 lbl_80506D98[0x10];
static u8 lbl_80506DA8[0x10];
static u8 lbl_80506DB8[0x10];
static u8 lbl_80506DC8[0x10];
static u8 lbl_80506DD8[0x10];
static u8 lbl_80506DE8[0x1A0];
static u8 lbl_80506F88[0x260];
static u8 lbl_805071E8[0x400];

struct MsgEntry_80301CD0 {
    char text[0x100];
    s32 f100;
    s32 f104;
    int f108;
    s32 f10c;
    s32 f110;
    s32 f114;
    u8 f118;
    u8 f119;
    u8 f11a;
    u8 pad11b;
};

static inline void clearMessageEntry(MsgEntry_80301CD0* entry, const int index) {
    entry->f118 = 0;
    entry->f119 = 0;
    entry->f104 = 0;
    entry->f100 = 0;
    entry->f114 = 0;
    entry->f108 = index;
    entry->f10c = 0;
    entry->text[0] = 0;
}

static inline void clearMessageEntries(MsgEntry_80301CD0* entries) {
    for (int index = 0; index < 32; index++) clearMessageEntry(entries + index, index);
}
static inline void clearMessageQueue(int* head, int* tail, MsgEntry_80301CD0* entries) {
    *head = 0;
    *tail = 0;
    int index;
    for (index = 0; index < 32; index++) clearMessageEntry(entries + index, index);
}
extern u8 lbl_8053AD20[4];
extern u8 lbl_80541618[4];

struct TextCall_80301CD0 {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual char* convert(u32 tag, const char* src);
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual s32 measure(const char* s);
};
struct Game_80301CD0;
extern Game_80301CD0* lbl_8053AAF8;
extern "C" char* strcpy(char*, const char*);

struct Slot_80301CD0 {
    u8 id;
    u8 f1;
    u8 f2;
    u8 type : 3;
    u8 big : 1;
    u8 rotate : 1;
    u8 idHi : 2;
    u8 flag : 1;
};

static inline void resetMessageSlots(Slot_80301CD0* slots) {
    for (int index = 0; index < 19; index++) {
        Slot_80301CD0* a = slots + index;
        Slot_80301CD0* b = a + 19;
        a->flag = 1;
        a->f2 = 0x80;
        b->flag = 1;
        b->f2 = 0x80;
    }
}
struct Rec2_80301CD0 {
    u8 a : 2;
    u8 flag : 1;
    u8 b : 3;
    u8 c : 2;
};

struct Rec3_80301CD0 {
    u8 y : 4;
    u8 m : 2;
    u8 lo : 2;
};

struct Rec5_80301CD0 {
    u8 flag : 1;
    u8 b6 : 1;
    u8 two : 2;
    u8 lo : 4;
};

// Nibble / bit-field views of bytes 1, 4, 5 and 6 of the 0x68-byte status record.
struct Nib_80301CD0 {
    u8 hi : 4;
    u8 lo : 4;
};
struct Rec4a_80301CD0 {
    u8 hi : 3;
    u8 lo : 5;
};
struct Rec4b_80301CD0 {
    u8 flag : 1;
    u8 two : 2;
    u8 lo : 5;
};
struct Rec5a_80301CD0 {
    u8 flag : 1;
    u8 lo : 7;
};
struct Rec6_80301CD0 {
    u8 hi : 6;
    u8 lo : 2;
};

static inline BOOL tu80301_isPlayerOn(s32 i) {
    return (((u8*)lbl_8053AAF8)[0x82] & (u8)(1 << i)) ? TRUE : FALSE;
}

static inline u8 tu80301_isState7(s32 state) { return state == 7; }

struct Hi_80301CD0 {
    u8 y : 4;
    u8 lo : 4;
};

struct Ctl4_80301CD0 {
    u8 y : 4;
    u8 x : 1;
    u8 mode : 2;
    u8 flag : 1;
};

struct Ctl3_80301CD0 {
    u8 yh : 3;
    u8 yl : 1;
    u8 x : 1;
    u8 mode : 2;
    u8 flag : 1;
};

static inline u8 tu80301_roomVisible(s32 owner) {
    u8 active = 0;
    if (fn_8022F5B0(owner)) {
        s32 room = fn_8023DE58(owner);
        if (!fn_802D7804(fn_802D6A9C(), room, 2)) active = 1;
    }
    return active;
}

static inline void tu80301_clearCtl(u8* q, int count) {
    for (; count > 0; count--) {
        ((Ctl3_80301CD0*)(q + 0x1b))->flag = 1;
        q[0x1a] = 0x80;
        q[0x19] = 0xe0;
        ((Ctl3_80301CD0*)(q + 0x1b))->mode = 0;
        q[0x18] = 0;
        ((Ctl3_80301CD0*)(q + 0x1b))->yh = 0;
        ((Ctl3_80301CD0*)(q + 0x1b))->yl = 0;
        q += 4;
    }
}

struct Packet_80301CD0 {
    u8 checksum, f1, f2;
    u8 code : 4;
    u8 rest : 4;
};

static inline u32 tu80301_swapWord(u32 word) {
    Slot_80301CD0 out;
    u8* bytes = (u8*)&word;
    out.id = bytes[3];
    out.f1 = bytes[2];
    out.f2 = bytes[1];
    ((u8*)&out)[3] = bytes[0];
    return *(u32*)&out;
}

struct Hdr_80301CD0 {
    u8 f0;
    u8 f1;
    u8 pad2_7 : 1;
    u8 side : 1;
    u8 pad2_5 : 1;
    u8 count : 3;
    u8 player : 2;
    u8 pad3 : 6;
    u8 kind : 2;
    u8 pad4[0x18 - 4];
    Slot_80301CD0 slots[19];
};

static inline s32 tu80301_rank(s32 mask, s32 player, s32 index) {
    s32 rank;
    if (((mask >> index) & 1) != ((mask >> ((s32*)lbl_80506DD8)[player]) & 1)) {
        rank = -1;
    } else {
        rank = lbl_80506DA8[player * 4 + index];
    }
    return rank;
}
static inline s32 tu80301_rankTables(s32 mask, s32 index, s32 ref, u8* ranks) {
    if (((mask >> index) & 1) != ((mask >> ref) & 1)) return -1;
    return ranks[index];
}
extern "C" s32 fn_803074A4(s32, s32);
extern "C" void fn_80302C34(u8*, s32, s32, s32, u8);

// The four player sprites of a status record.
struct PlayerRow_80301CD0 {
    u8 f0;
    u8 mask : 4;
    u8 lo : 4;
    u8 pad2_5 : 3;
    u8 count : 3;
    u8 pad2_0 : 2;
    u8 pad3[5];
    Slot_80301CD0 slots[4];
};

// A player's two sprite lists (the 0x98-byte entries of lbl_80506F88).
struct SpriteLists_80301CD0 {
    Slot_80301CD0 left[19];
    Slot_80301CD0 right[19];
};

// Sorts the player indices in order by rank, highest first, then by their sprites' y.
static inline void tu80301_sortPlayers(s32* order, const PlayerRow_80301CD0* row, s32 slot) {
    s32* first = order;
    s32 mask = row->mask;
    for (int n = 3; n > 0; n--) {
        s32* p = first;
        for (int i = 0; i < n; i++, p++) {
            if (tu80301_rank(mask, slot, p[0]) < tu80301_rank(mask, slot, p[1]) ||
                (tu80301_rank(mask, slot, p[0]) == tu80301_rank(mask, slot, p[1]) &&
                 row->slots[p[0]].f1 < row->slots[p[1]].f1)) {
                s32 temp = p[0];
                p[0] = p[1];
                p[1] = temp;
            }
        }
    }
}

static inline s32 tu80301_slotRank(const Slot_80301CD0* slot) {
    return fn_803074A4(slot->type, slot->id | (slot->idHi << 8));
}

extern "C" u8 fn_80301CD0(void* p) {
    s32 i = fn_8022F340();
    if (lbl_8053ACE8[i] != 0 &&
        (lbl_8053ACEC[i] < 2 || (lbl_8053ACEC[i] == 2 && lbl_8053ACF0[i] < 0x10))) {
        return 1;
    }
    return 0;
}

extern "C" u8 fn_80301D30(s32 i) {
    if (lbl_8053ACEC[i] > 1) {
        return lbl_8053ACE8[i];
    }
    return 0;
}

extern "C" u8 fn_8023ED8C(s32 p);
extern "C" s32 fn_8023ECF0(s32 p);
extern "C" void fn_80301D54(s32 p) {
    s32 i = ((s32 (*)(s32))fn_8022F340)(p);
    if (lbl_8053ACF0[i] == 0) {
        lbl_8053ACE8[i] = 0;
        lbl_8053ACEC[i] = 0;
        lbl_8053ACF4[i] = 0;
    } else {
        lbl_8053ACEC[i] = 0xff;
    }
    lbl_8053ACF8[p] = 0;
    if (fn_8023ED8C(p)) {
        s32 n = fn_8023ECF0(p);
        if (n == fn_8022EA0C(n)) {
            fn_80301D54(n);
        }
    }
}

extern "C" void fn_803020C8(s32 a, s32 b, s32 c, u8 d) {
    s32 slot = fn_8022F340();
    if ((((u8*)lbl_8053AAF8)[0x82] & (u8)(1 << slot)) == 0) {
        return;
    }
    if (b < 8) {
        if (c < 8) {
            lbl_8053ACE8[slot] = 0;
        } else if (c == 8 || fn_802D7804(fn_802D6A9C(), c, 1) != 0) {
            lbl_8053ACE8[slot] = 1;
        } else {
            lbl_8053ACE8[slot] = 3;
        }
    } else if (b == 8 || fn_802D7804(fn_802D6A9C(), b, 1) != 0) {
        if (c < 8) {
            lbl_8053ACE8[slot] = 3;
            lbl_8053ACF8[a] = 1;
        } else if (c == 8 || fn_802D7804(fn_802D6A9C(), c, 1) != 0) {
            lbl_8053ACE8[slot] = 2;
        } else {
            lbl_8053ACE8[slot] = 2;
            lbl_8053ACF8[a] = 1;
        }
    } else {
        if (c < 8) {
            lbl_8053ACE8[slot] = 3;
        } else if (c == 8 || fn_802D7804(fn_802D6A9C(), c, 1) != 0) {
            lbl_8053ACE8[slot] = 1;
        } else {
            lbl_8053ACE8[slot] = 2;
        }
    }
    ((s32*)lbl_80506D88)[slot] = b;
    ((s32*)lbl_80506D98)[slot] = c;
    switch (d) {
    case 0:
        lbl_8053ACF4[slot] = 0;
        break;
    case 2:
        lbl_8053ACF4[slot] = 0x5a;
        break;
    default:
        lbl_8053ACF4[slot] = 0x14;
        break;
    }
}

extern "C" void fn_80302F9C(u8*, u8, u8, f32);
#pragma opt_common_subs on
#pragma opt_propagation off
extern "C" void fn_803022C4(u8* in, s32 slot, u8 a0, u8 m0) {
    s32 order[4];
    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;
    s32* cur = &order[3];
    tu80301_sortPlayers(order, (PlayerRow_80301CD0*)in, slot);
    SpriteLists_80301CD0* lists = (SpriteLists_80301CD0*)(lbl_80506F88 + slot * 0x98);
    s32 left = 18;
    s32 right = 18;
    s32 count = 3;
    Slot_80301CD0* last = &lists->left[18];
    Slot_80301CD0* s = last;
    for (; left >= 0; s--, left--) {
        if (s->flag != 1 || s->f2 != 0x80) break;
    }
    for (; right >= 0; last--, right--) {
        if (last[19].flag != 1 || last[19].f2 != 0x80) break;
    }
    if (((PlayerRow_80301CD0*)in)->count <= 1) m0 = 1;
    while (left >= 0 || right >= 0 || count >= 0) {
        s32 rank = count >= 0 ? tu80301_rank(((PlayerRow_80301CD0*)in)->mask, slot, *cur) : 255;
        s32 lr = left >= 0 ? tu80301_slotRank(&lists->left[left]) : 255;
        s32 rr = right >= 0 ? tu80301_slotRank(&lists->right[right]) : 255;
        if (right >= 0 &&
            (count < 0 || rr < rank || (rr == rank && ((PlayerRow_80301CD0*)in)->slots[*cur].f1 >= lists->right[right].f1)) &&
            (left < 0 || lr > rr || (lr == rr && lists->left[left].f1 >= lists->right[right].f1))) {
            if (rr >= 2) fn_80302F9C((u8*)&lists->right[right], a0, m0, lbl_80506D78[slot]);
            for (right--; right >= 0; right--) {
                if (lists->right[right].flag != 1 || lists->right[right].f2 != 0x80) break;
            }
        } else if (left >= 0 &&
                   (count < 0 || lr < rank || (lr == rank && ((PlayerRow_80301CD0*)in)->slots[*cur].f1 >= lists->left[left].f1))) {
            if (lr >= 2) fn_80302F9C((u8*)&lists->left[left], a0, m0, lbl_80506D78[slot]);
            for (left--; left >= 0; left--) {
                if (lists->left[left].flag != 1 || lists->left[left].f2 != 0x80) break;
            }
        } else {
            if (tu80301_rank(((PlayerRow_80301CD0*)in)->mask, slot, *cur) >= 2)
                fn_80302C34((u8*)&((PlayerRow_80301CD0*)in)->slots[*cur], slot, *cur, ((PlayerRow_80301CD0*)in)->mask, a0);
            cur--;
            count--;
        }
    }
}
// Draws a player's sprites that go behind the room's, with the players' among them by rank and y.
extern "C" void fn_8030275C(PlayerRow_80301CD0* __restrict row, s32 slot, u8 a0, u8 m0) {
    s32 order[4];
    s32* p;
    s32* first;
    s32 ref;
    s32 x;
    s32 y;
    s32 n;
    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;
    first = order;
    for (n = 3; n > 0; n--) {
        p = first;
        for (s32 i = 0; i < n; i++, p++) {
            x = p[0];
            ref = ((s32*)lbl_80506DD8)[slot];
            s32 rankX = tu80301_rankTables(row->mask, x, ref, &lbl_80506DA8[slot * 4]);
            y = p[1];
            if (rankX < tu80301_rankTables(row->mask, y, ref, &lbl_80506DA8[slot * 4]) ||
                (tu80301_rankTables(row->mask, x, ref, &lbl_80506DA8[slot * 4]) ==
                     tu80301_rankTables(row->mask, y, ref, &lbl_80506DA8[slot * 4]) &&
                 row->slots[x].f1 < row->slots[y].f1)) {
                p[0] = y;
                p[1] = x;
            }
        }
    }

    SpriteLists_80301CD0* lists = &((SpriteLists_80301CD0*)lbl_80506F88)[slot];
    s32 left = 18;
    s32 right = 18;
    s32 count = 3;
    Slot_80301CD0* sprite;
    Slot_80301CD0* last = &lists->left[18];
    for (sprite = last; left >= 0; sprite--, left--) {
        if (sprite->flag != 1 || sprite->f2 != 0x80) break;
    }
    for (; right >= 0; last--, right--) {
        if (last[19].flag != 1 || last[19].f2 != 0x80) break;
    }
    if (row->count <= 1) {
        m0 = 1;
    }

    while (left >= 0 || right >= 0 || count >= 0) {
        s32 leftRank;
        s32 rank = count >= 0 ? tu80301_rank(row->mask, slot, order[count]) : 0xff;
        leftRank = left >= 0 ? tu80301_slotRank(&lists->left[left]) : 0xff;
        s32 rightRank = right >= 0 ? tu80301_slotRank(&lists->right[right]) : 0xff;
        if (right >= 0 &&
            (count < 0 || rightRank < rank ||
             (rightRank == rank && row->slots[order[count]].f1 >= lists->right[right].f1)) &&
            (left < 0 || leftRank > rightRank ||
             (leftRank == rightRank && lists->left[left].f1 >= lists->right[right].f1))) {
            if (rightRank >= 2) {
                right = 0;
            } else {
                fn_80302F9C((u8*)&lists->right[right], a0, m0, lbl_80506D78[slot]);
            }
            right--;
            for (; right >= 0; right--) {
                if (lists->right[right].flag != 1 || lists->right[right].f2 != 0x80) break;
            }
        } else if (left >= 0 &&
                   (count < 0 || leftRank < rank ||
                    (leftRank == rank && row->slots[order[count]].f1 >= lists->left[left].f1))) {
            if (leftRank >= 2) {
                left = 0;
            } else {
                fn_80302F9C((u8*)&lists->left[left], a0, m0, lbl_80506D78[slot]);
            }
            left--;
            for (; left >= 0; left--) {
                if (lists->left[left].flag != 1 || lists->left[left].f2 != 0x80) break;
            }
        } else {
            if (tu80301_rank(row->mask, slot, order[count]) >= 2) {
                count = 0;
            } else {
                fn_80302C34((u8*)&row->slots[order[count]], slot, order[count], row->mask, a0);
            }
            count--;
        }
    }
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
extern "C" void fn_80302C34(u8* __restrict p, s32 player, s32 index, s32 bits, u8 flag) {
    u8* effect;
    s32 off;
    s32 x;
    s32 y;
    s32 id;
    DrawRec rec;
    f32 mtx[3][4];
    f32 pos[3];
    Slot_80301CD0* slot=(Slot_80301CD0*)p;
    u8 b3=p[3];
    x=((b3&1)<<8)|slot->f2;
    y=slot->f1;
    if(x!=0x180 && y!=0xe0 && (effect=lbl_8053ACFC)[(u32)index]<17) {
    if(x>=0x180) x|=-0x100;
    if(y>=0xe0) y|=-0x100;
    off=player*4;
    id=slot->id|(slot->idHi<<8);
    if(lbl_80506DC8[off+index]!=0) ((u8*)&rec.w10)[3]=0xa0;
    if((((u8)bits >> index)&1)!=0) {
        for(int i=0;i<16;i++) rec.ids[i]=7;
    } else rec.ids[7]=index+12;
    if(fn_80237060(index)>=2) rec.ids[10]=6;
    f32 fy;
    f32 fx;
    fx=x;
    fy=y;
    pos[0]=fx;
    pos[1]=fy;
    pos[2]=0.0f;
    u32 n=effect[index];
    if(n!=0) {
        f32 step=0.0625f;
        PSMTXScale(mtx,1.0f-0.75f*(f32)n*step,1.0f,(f32)n*step+1.0f);
    } else if(lbl_80506DB8[off+index]==1) PSMTXScale(mtx,1.0f,1.0f,0.5f);
    else PSMTXScale(mtx,1.0f,1.0f,1.0f);
    rec.b2c=0;
    rec.b26=0;
    rec.b2d=0;
    if(flag==0) rec.w34=2;
    rec.b1f=0;
    rec.w38=0;
    rec.w18=mtx;
    void* obj=*(void**)((u8*)lbl_8053AAF8+0xa4);
    void* res=((JKRFileLoader*)obj)->getResource(0x534f4220,"player_sob.bin");
    fn_802F86CC(*(void**)(lbl_8053AB10+0x20),pos,res,id,1.0f,1.0f,&rec);
    }
}

#pragma opt_strength_reduction reset
#pragma opt_common_subs reset

extern const f32 lbl_80541630;
extern "C" void fn_80302F9C(u8* p, u8 a2, u8 a3, f32 ang) {
    s32 x;
    s32 y;
    s32 id;
    Slot_80301CD0* slot = (Slot_80301CD0*)p;
    u8 b3 = p[3];
    x = ((b3 & 1) << 8) | slot->f2;
    y = slot->f1;
    if (x == 0x180 || y == 0xe0) {
        return;
    }
    if (x >= 0x180) x |= -0x100;
    if (y >= 0xe0) y |= -0x100;
    id = slot->id | (slot->idHi << 8);
    f32 pos[3];
    f32 fy;
    f32 fx;
    fx = x;
    fy = y;
    pos[0] = fx;
    pos[1] = fy;
    pos[2] = 0.0f;
    DrawRec rec;
    f32 mtx[3][4];
    rec.b2c = 0;
    rec.b26 = 0;
    rec.b2d = 0;
    if (a2 == 0) rec.w34 = 2;
    rec.b1f = 0;
    rec.w38 = 0;

    if (slot->type == 2 && id >= 0x200) {
        id &= 0x1ff;
        if (slot->big == 1) {
            PSMTXScale(mtx, 2.0f, 2.0f, -2.0f);
        } else {
            PSMTXScale(mtx, 1.0f, 1.0f, -1.0f);
        }
    } else if (slot->rotate == 1) {
        PSMTXScale(mtx, 1.0f, 1.0f, 1.0f);
        if (slot->big == 1) {
            sobRotMtx(mtx, lbl_80541630, ang, lbl_80541630, 1.5f);
        } else {
            sobRotMtx(mtx, lbl_80541630, ang, lbl_80541630, 0.75f);
        }
        for (int i = 0; i < 16; i++) rec.ids[i] = 7;
    } else if (slot->big == 1 || (slot->type == 2 && id >= 0x39 && id < 0x45)) {
        PSMTXScale(mtx, 2.0f, 2.0f, 2.0f);
    } else {
        PSMTXScale(mtx, 1.0f, 1.0f, 1.0f);
    }

    rec.w18 = mtx;
    if (a3) rec.b1e = 2;
    else rec.b1e = 1;

    if (slot->type < 2) {
        if ((id >= 0x37 && id < 0x41) || (id >= 0x3cd && id < 0x3ce)) {
            ((u8*)&rec.w10)[3] = 0xa0;
        } else if (id == 0x2a8 || id == 0x2a9) {
            id -= 3;
        }
        void* obj = *(void**)((u8*)lbl_8053AAF8 + 0xa4);
        void* res = ((JKRFileLoader*)obj)->getResource(0x534F4220, "enemy_both2_sob.bin");
        fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), pos, res, id, 1.0f, 1.0f, &rec);
    } else if (slot->type == 2) {
        void* obj = *(void**)((u8*)lbl_8053AAF8 + 0xa4);
        void* res = ((JKRFileLoader*)obj)->getResource(0x534F4220, "enemy_both_sob.bin");
        fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), pos, res, id, 1.0f, 1.0f, &rec);
    } else {
        if (slot->type & 4) {
            rec.ids[7] = (slot->type & 3) + 0xc;
        }
        void* obj = *(void**)((u8*)lbl_8053AAF8 + 0xa4);
        void* res = ((JKRFileLoader*)obj)->getResource(0x534F4220, "player_sob.bin");
        fn_802F86CC(*(void**)(lbl_8053AB10 + 0x20), pos, res, id, 1.0f, 1.0f, &rec);
    }
}

// Player-state accessors (0x80303750..).
static inline u8 tu80301_changed(s32 i) {
    if (lbl_80504A18[i] == lbl_80504A28[i]) {
        return 0;
    }
    return 1;
}

extern "C" void fn_8030361C() {
    for (s32 i = 0; i < 4; i++) {
        MsgEntry_80301CD0* e = &((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380))[lbl_80504A18[i]];
        while (e != &((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380))[lbl_80504A28[i]]) {
            if (e->f118 == 1 && e->f104 == 0) {
                u32 c = e->f114;
                if (c == 0x600C000 || c == 0x600E000 || c == 0x6000000 || c == 0x5000001 || c == 0x6017000) {
                    e->f118 = 0;
                    e->f119 = 0;
                    e->f104 = 0;
                    e->text[0] = 0;
                    if (e->f108 == lbl_80504A18[i]) {
                        do {
                            lbl_80504A18[i]++;
                            if (lbl_80504A18[i] >= 0x20) {
                                lbl_80504A18[i] = 0;
                            }
                        } while (lbl_80504A18[i] != lbl_80504A28[i] && ((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380))[lbl_80504A18[i]].f118 == 0);
                    }
                }
            }
            if (e->f108 < 0x1f) {
                e++;
            } else {
                e = (MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380);
            }
        }
        lbl_8053AD20[i] = 0;
    }
}

extern "C" u8 fn_80303750(void* p) {
    s32 i = fn_8022F340();
    u8 r = fn_8030A308(lbl_8053AD30, fn_8030AAF4(i));
    if (r) {
        r = tu80301_changed(i);
        if (!r) {
            r = lbl_8053ACD4[i];
        }
    }
    return r;
}

extern "C" void fn_803037D4(void* p, u32 v) {
    s32 i = fn_8022F340();
    if (v > lbl_80506D38[i]) {
        lbl_80506D38[i] = v;
    }
}

extern "C" u8 fn_8030381C(void* p) {
    s32 i = fn_8022F340();
    if ((u8)fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
        return lbl_8053ACE0[i];
    }
    return 0;
}

extern "C" s32 fn_80403284(const char*);
// Queues a message for player i; what fn_80304C10 does out of line.
static inline u8 tu80301_pushText(s32 i, const char* str, u32 color, u8 b, s32 id) {
    if (str == NULL) {
        return 0;
    }
    if (!fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
        return 0;
    }
    MsgEntry_80301CD0* e = &((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380))[lbl_80504A28[i]];
    e->f104 = 0;
    s32 len;
    if (color == 0x600C000 || color == 0x600E000) {
        len = fn_80403284(str);
    } else {
        len = (*(TextCall_80301CD0**)((u8*)lbl_8053AAF8 + 0xa4))
                  ->measure((*(TextCall_80301CD0**)((u8*)lbl_8053AAF8 + 0xa4))->convert('????', str));
    }
    e->f100 = (len + 3) / 4;
    e->f114 = color;
    e->f119 = 0;
    e->f11a = b;
    e->f110 = id;
    e->f118 = 1;
    e->f10c = 0;
    strcpy(e->text, str);
    lbl_80504A28[i]++;
    if (lbl_80504A28[i] >= 0x20) {
        lbl_80504A28[i] = 0;
    }
    return 1;
}

extern "C" int sprintf(char*, const char*, ...);
extern "C" const char* fn_802D9C4C(char*);
extern "C" const char* fn_802D9C1C(char*);
extern "C" u8 fn_80304C10(s32 i, char* str, u32 color, u8 b, s32 id);
extern u8 lbl_80471208[];
extern u8 lbl_8053ACE4[4];
extern "C" void fn_80303870(s32 i) {
    char buf28[0x20];
    char buf8[0x20];

    const char* str = fn_802D9C4C((char*)fn_802D6A9C());
    if (str[0] != 'c') {
        sprintf(buf28, "bg_%s_sch.szs", str);
        tu80301_pushText(i, buf28, 0x6000000, 1, 0);
    } else {
        tu80301_pushText(i, "bg_c2_sch.szs", 0x6000000, 1, 0);
    }
    sprintf(buf8, "bg_%s_gb_scl.szs", str);
    tu80301_pushText(i, buf8, 0x5000001, 1, 0);
    sprintf(buf28, "gb_ch_obj_tr_sch%s.szs", fn_802D9C1C((char*)fn_802D6A9C()));
    tu80301_pushText(i, buf28, 0x6017000, 1, 0);
    lbl_8053ACE4[i] = 1;
}

extern "C" s32 fn_801365A8();
extern "C" void fn_80303CE4(s32 i) {
    int j;
    lbl_80506D38[i] = 0;
    lbl_8053ACE0[i] = 0;
    lbl_8053ACE4[i] = 0;
    lbl_8053ACD4[i] = 1;
    ((u32*)lbl_80506D88)[i] = 0;
    ((u32*)lbl_80506D98)[i] = 0;
    lbl_8053ACE8[i] = 0;
    lbl_8053ACEC[i] = 0;
    lbl_8053ACF0[i] = 0;
    lbl_8053ACF8[i] = 0;
    lbl_8053ACFC[i] = 0;
    lbl_80504A28[i] = lbl_80504A18[i] = j = 0;
    clearMessageEntries((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380));
    for (j = 0; j < 0x2000; j++) {
        ((u32*)(lbl_804DBC18 + i * 0x8000))[j] = 0xCDCDCDCD;
    }

    tu80301_pushText(i, "end_code_scl.bin", 0xAAAAAAAA, 0, 0);
    tu80301_pushText(i, "sound_data.szs", 0x02033000, 1, 0);
    tu80301_pushText(i, "gb_ch_obj_base_sch.szs", 0x06010000, 1, 0);
    tu80301_pushText(i, "gb_cl_obj_base_scl.szs", 0x05000201, 1, 0);
    tu80301_pushText(i, "player_sch.szs", 0x02034000, 1, 0);
    tu80301_pushText(i, "bg_a_spl.szs", 0x0203C000, 1, 0);
    tu80301_pushText(i, "player_sob.szs", 0x02010000, 1, 0);
    tu80301_pushText(i, "enemy_both_sob.szs", 0x02021000, 1, 0);
    tu80301_pushText(i, "enemy_both2_sob.szs", 0x02018E00, 1, 0);
    if (fn_801365A8() == 2) {
        tu80301_pushText(i, "moji_japan_test_sch.szs", 0x02038000, 1, 0);
    } else if (fn_801365A8() == 0 || fn_801365A8() == 1) {
        tu80301_pushText(i, "moji_english_sch.szs", 0x02038000, 1, 0);
    }
    tu80301_pushText(i, "end_code_scl.bin", 0xFFFFFFFF, 0, 0);
}

// ---- stub_803074a4.cpp ----
extern "C" void* fn_802D6A9C();
extern "C" char* fn_802D8128(void*, s32);
extern "C" char* fn_802D8228(void*, s32);
extern "C" s32 fn_80403284(const char*);
extern "C" char* strcpy(char*, const char*);

static inline void tu80301_pushMsg(s32 i, char* str, s32 id, s32 color) {
    MsgEntry_80301CD0* e = &((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380))[lbl_80504A28[i]];
    e->f104 = 0;
    e->f100 = (fn_80403284(str) + 3) / 4;
    e->f114 = color;
    e->f119 = 0;
    e->f11a = 1;
    e->f110 = id;
    e->f118 = 1;
    e->f10c = 0;
    strcpy(e->text, str);
    lbl_80504A28[i]++;
    if (lbl_80504A28[i] >= 0x20) {
        lbl_80504A28[i] = 0;
    }
}

extern "C" u8 fn_803049F0(void* p, s32 id) {
    s32 i = fn_8022F340();
    char* str = fn_802D8128(fn_802D6A9C(), id);
    if (str == NULL) {
        return 0;
    }
    if (!fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
        return 0;
    }
    tu80301_pushMsg(i, str, id, 0x600C000);
    return 1;
}

extern "C" u8 fn_80304B00(void* p, s32 id) {
    s32 i = fn_8022F340();
    char* str = fn_802D8228(fn_802D6A9C(), id);
    if (str == NULL) {
        return 0;
    }
    if (!fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
        return 0;
    }
    tu80301_pushMsg(i, str, id, 0x600E000);
    return 1;
}


struct TextMgr_80301CD0 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual char* convert(u32 tag, const char* src);
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual s32 measure(const char* s);
};
struct Game_80301CD0 {
    u8 pad0[0xa4];
    TextMgr_80301CD0* text;
};
extern Game_80301CD0* lbl_8053AAF8;

struct Ent_803066F0 {
    s32 prio;
    u8 pad4[4];
    s32 f8;
    u8 padc[4];
    u8 f10[0xc];
    u32 f1c;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
    u8 f24;
    u8 f25;
    u8 pad26[2];
};
struct Out_803066F0 {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 f20 : 3;
    u8 f21 : 1;
    u8 f22 : 1;
    u8 f1c : 2;
    u8 hi : 1;
};
static inline u8 isMode11_803066F0(u8* g) {
    u8 r = *(s32*)(g + 0x4c) == 11;
    return r;
}
static inline bool isMode_803066F0(s32 m) {
    return *(s32*)((u8*)lbl_8053AAF8 + 0x4c) == m;
}
static inline u8 isMode11b_803066F0(u8* g) {
    u8 r = isMode_803066F0(11);
    return r;
}

extern "C" u8 fn_80304C10(s32 i, char* str, u32 color, u8 b, s32 id) {
    if (str == NULL) {
        return 0;
    }
    if (!fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
        return 0;
    }
    MsgEntry_80301CD0* e = &((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380))[lbl_80504A28[i]];
    e->f104 = 0;
    s32 len;
    if (color == 0x600C000 || color == 0x600E000) {
        len = fn_80403284(str);
    } else {
        len = lbl_8053AAF8->text->measure(lbl_8053AAF8->text->convert('????', str));
    }
    e->f100 = (len + 3) / 4;
    e->f114 = color;
    e->f119 = 0;
    e->f11a = b;
    e->f110 = id;
    e->f118 = 1;
    e->f10c = 0;
    strcpy(e->text, str);
    lbl_80504A28[i]++;
    if (lbl_80504A28[i] >= 0x20) {
        lbl_80504A28[i] = 0;
    }
    return 1;
}

extern "C" void fn_80304D64(s32 unused = 0) {
    Elem28_80301CD0* e;
    for (s32 i = 0; i < 4; i++) {
        e = lbl_80504A38[i];
        for (int j = 0; j < 16; j++) {
            if (e->f25 == 1) {
                e->f24 = 0;
                e->f25 = 0;
                e->f4 = -1;
            } else if (e->f24 == 1 && e->f0 < 5) {
                e->f0++;
            }
            e++;
        }
        e = lbl_80505438[i];
        for (int j = 0; j < 40; j++) {
            if (e->f25 == 1 && e->f0 == 0) {
                e->f24 = 0;
                e->f25 = 0;
                e->f4 = -1;
                e->fc = -1;
            } else if (e->f25 == 1) {
                e->fc = -1;
                e->f0 = 0;
            } else if (e->f24 == 1 && e->f0 < 5) {
                e->f0++;
            }
            e++;
        }
    }
}

extern u8 lbl_804DB798[4][0xe0];
extern f64 lbl_80541668;
extern u8 lbl_8053AD04[4],lbl_8053AD28[4],lbl_8053AD34[4];
extern volatile u8 lbl_8053AD24[4],lbl_8053AD1C[4];
// The link transfer's read position and length.
extern volatile u16 lbl_8053AD0C[4];
extern volatile u16 lbl_8053AD14[4];
extern "C" s32 AnimTable_IsField0xe0LessThan3(void*,s32);
extern "C" u8 fn_8022F64C(s32);
extern "C" void fn_802F53F4(u8*,s32,u8*);
extern "C" u16 fn_8037F0CC(s32);
extern "C" void fn_80303CE4(s32);
extern "C" void fn_80307B58(s32,s32,u8);
extern "C" u8 fn_80309A38(void*,s32);
extern "C" u8* fn_80403328(const char*);
static inline void tu80301_fadeStep(s32 i,s32 owner,bool advance) {
    switch(lbl_8053ACEC[i]) {
    case 0:
        if(lbl_8053ACE8[i]){lbl_8053ACF0[i]=0;lbl_8053ACEC[i]++;}
        break;
    case 1:
        lbl_8053ACF0[i]++;
        if((lbl_8053ACE8[i]==1&&fn_8022F64C(owner))||(lbl_8053ACE8[i]!=1&&lbl_8053ACF0[i]>=lbl_8053ACF4[i])){
            lbl_8053ACF0[i]=0;lbl_8053ACEC[i]++;
        }
        break;
    case 2:
        if(lbl_8053ACE8[i]==1){if(lbl_8053ACF0[i]<31)lbl_8053ACF0[i]++;else if(advance)lbl_8053ACEC[i]++;}
        else{if(lbl_8053ACF0[i]<16)lbl_8053ACF0[i]++;else if(advance)lbl_8053ACEC[i]++;}
        break;
    case 3:
        if(advance){if(lbl_8053ACF0[i])lbl_8053ACF0[i]--;break;}
    default:
        if(advance){lbl_8053ACE8[i]=0;lbl_8053ACEC[i]=0;lbl_8053ACF0[i]=0;lbl_8053ACF4[i]=0;}
        else if(lbl_8053ACF0[i]==0){lbl_8053ACE8[i]=0;lbl_8053ACEC[i]=0;lbl_8053ACF4[i]=0;}
        else lbl_8053ACF0[i]--;
    }
}
static inline void tu80301_fadeCounter(s32 owner) {
    if(lbl_8053ACF8[owner]){if(lbl_8053ACFC[owner]<17)lbl_8053ACFC[owner]++;}
    else lbl_8053ACFC[owner]=0;
}
static inline void tu80301_packetChecksum(u8* p,MsgEntry_80301CD0* entries,s32 head) {
    u32 sum=0;
    if(entries[head].f118==0) {
        int i;u8* q=p+8;int limit=lbl_80541618[lbl_8053AD08]*4;
        for(i=8;i<limit;i++)sum+=*q++;
    }else{
        int i;u8* q=p+8;int limit=lbl_80541618[lbl_8053AD08]*4;
        for(i=8;i<limit;i++)sum+=*q++;
    }
    p[0]=sum;
}

// A player's packet, link data, message words and message queue.
#define PACKET_OF(player) (lbl_80506DE8 + (player) * 0x68)
#define LINK_DATA_OF(player) ((volatile u16*)(lbl_805071E8 + (player) * 0x100))
#define MSG_WORDS_OF(player) ((u32*)(lbl_804DBC18 + (player) * 0x8000))
#define MSG_QUEUE_OF(player) ((MsgEntry_80301CD0*)(lbl_804FBC18 + (player) * 0x2380))

// Fills the packet's payload with the player's next link words, zero-padded.
static inline void tu80301_fillPacket(s32 i) {
    s32 n;
    s32 limit = lbl_80541618[lbl_8053AD08] - 2;
    for (n = 0; n < limit; n++) {
        u32 high = LINK_DATA_OF(i)[lbl_8053AD0C[i] + 1];
        u32 low = LINK_DATA_OF(i)[lbl_8053AD0C[i]];
        u32 word = (high << 16) | low;
        ((u32*)PACKET_OF(i))[n + 2] = tu80301_swapWord(word);
        lbl_8053AD0C[i] += 2;
        if (lbl_8053AD0C[i] >= lbl_8053AD14[i]) {
            lbl_8053AD24[i] = 1;
            lbl_8053AD1C[i] = 0;
            ((Packet_80301CD0*)PACKET_OF(i))->code = 12;
            n++;
            break;
        }
    }
    for (; n < limit; n++) ((u32*)PACKET_OF(i))[n + 2] = 0;
}

// Counts the connected pads and turns the count into an index.
static inline void tu80301_countPads(u8 (*pads)[0xe0]) {
    lbl_8053AD08 = 0;
    for (s32 k = 0; k < 4; k++) {
        if (pads[k][0xd8] || pads[k][0xd9]) lbl_8053AD08++;
    }
    if (lbl_8053AD08) lbl_8053AD08 = (lbl_8053AD08 - 1) & 3;
}
static inline u32 tu80301_nextWord(s32 i, MsgEntry_80301CD0* entry) {
    return MSG_WORDS_OF(i)[entry->f104++];
}
static inline u32 tu80301_textWord(u16* text, s32 n) {
    u32 high = text[n * 2];
    u32 low = text[n * 2 + 1];
    return (high << 16) | low;
}
static inline void tu80301_countPadStates(u8 (*pads)[0xe0]) {
    lbl_8053AD08 = 0;
    for (s32 k = 0; k < 4; k++) {
        u8* pad = pads[k];
        if (pad[0xd8] || pad[0xd9]) lbl_8053AD08++;
    }
    if (lbl_8053AD08) lbl_8053AD08 = (lbl_8053AD08 - 1) & 3;
}
// The states of the four pads.
static inline u8 (*tu80301_padStates())[0xe0] { return lbl_804DB798; }
// Joins two halfwords, the first one high.
static inline u32 tu80301_joinHalves(u32 high, u32 low) {
    return (high << 16) | low;
}
// Fills the packet's payload with the message's next words.
static inline void tu80301_fillMessage(s32 i, MsgEntry_80301CD0* entry) {
    for (s32 n = 0; n < lbl_80541618[lbl_8053AD08] - 2; n++) {
        s32 next = entry->f104;
        entry->f104 = next + 1;
        ((u32*)PACKET_OF(i))[n + 2] = MSG_WORDS_OF(i)[next];
        if (entry->f104 >= entry->f100) {
            ((Packet_80301CD0*)PACKET_OF(i))->code = 8;
            entry->f10c = 60;
            break;
        }
    }
}
// Packs a message's text into the player's message words.
static inline void tu80301_packText(s32 i, u16* text, MsgEntry_80301CD0* entry) {
    for (s32 n = 0; n < entry->f100; n++) {
        u32 high = text[n * 2];
        u32 low = text[n * 2 + 1];
        MSG_WORDS_OF(i)[n] = (high << 16) | low;
    }
}
// A player's pad port.
struct PadPort_80301CD0 {
    s32 index;
    PadPort_80301CD0(s32 player) { index = player; }
};
// The message at the head of a player's queue.
static inline MsgEntry_80301CD0* tu80301_currentMessage(s32 player) {
    return &MSG_QUEUE_OF(player)[lbl_80504A18[player]];
}
// Whether a message meant for a room was queued for another room than the player's.
static inline s32 tu80301_isForOtherRoom(MsgEntry_80301CD0* entry, s32 owner) {
    if (entry->f118 == 1 && entry->f104 == 0 && (entry->f114 == 0x600c000 || entry->f114 == 0x600e000) &&
        entry->f110 != fn_8023DE58(owner)) {
        return 1;
    }
    return 0;
}
static inline u8 tu80301_isPadWaiting(s32 player) {
    return AnimTable_IsField0xe0LessThan3(lbl_8053AD30, fn_8030AAF4(player));
}
static inline u8 tu80301_padState(s32 player) {
    return fn_80309A38(lbl_8053AD30, fn_8030AAF4(player));
}

// Sums the packet's payload into its first byte.
static inline void tu80301_checksum(s32 i) {
    u32 sum = 0;
    if (MSG_QUEUE_OF(i)[lbl_80504A18[i]].f118 == 0) {
        int limit;
        u8* q;
        int b;
        q = PACKET_OF(i) + 8;
        limit = lbl_80541618[lbl_8053AD08] * 4;
        for (b = 8; b < limit; b++) sum += *q++;
    } else {
        int limit;
        u8* q;
        int b;
        q = PACKET_OF(i) + 8;
        limit = lbl_80541618[lbl_8053AD08] * 4;
        for (b = 8; b < limit; b++) sum += *q++;
    }
    PACKET_OF(i)[0] = sum;
}
extern "C" void fn_8030801C(s32 param_1, s32 i);
extern "C" void fn_80306A94(void* ctx, int player);
#pragma opt_common_subs off
// One player's part of the per-frame link update: fades, messages and link transfers.
static inline void tu80301_updatePlayer(s32 context, s32 i, s32 owner, u8 (*states)[0xe0]) {
    if ((u8)AnimTable_IsField0xe0LessThan3(lbl_8053AD30, fn_8030AAF4(i))) {
        if (lbl_8053ACD0 && tu80301_isPlayerOn(i)) {
            fn_80306A94((void*)context, i);
            fn_802F53F4(*(u8**)(lbl_8053AB10 + 0x20), i, PACKET_OF(i));
            lbl_80506D78[i] += lbl_80541668;
            tu80301_fadeStep(i, owner, false);
            tu80301_fadeCounter(owner);
        } else {
            fn_8030801C(context, i);
        }
        ((u32*)lbl_80506D48)[i] = (((u32*)lbl_80506D48)[i] + 1) & 3;
        return;
    }
    if (!fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
        MsgEntry_80301CD0* current = &MSG_QUEUE_OF(i)[lbl_80504A18[i]];
        if (current->f118 == 1) {
            current->f119 = 0;
            current->f104 = 0;
            current->f10c = 0;
        } else if (lbl_8053AD20[i] == 1 && lbl_8053AD24[i] != 1) {
            if (lbl_8053AD28[i] == 1) {
                lbl_8053AD0C[i] = lbl_8053AD14[i];
                lbl_8053AD24[i] = 1;
                lbl_8053AD1C[i] = 60;
            } else {
                do {
                    LINK_DATA_OF(i)[lbl_8053AD0C[i]++] = fn_8037F0CC(i);
                } while (fn_8037F1E4(i) == 3);
                lbl_8053AD24[i] = 1;
                lbl_8053AD1C[i] = 60;
            }
        }
        ((s32*)lbl_80506D58)[i] = 5;
        return;
    }
    if (!lbl_8053AD34[i]) {
        if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(i)) == 1 && lbl_8053ACD0 && tu80301_isPlayerOn(i) && fn_8023DE58(owner) >= 8) {
            (*(u8**)(lbl_8053AB10 + 0x20))[i + 0x12c] = 1;
        }
        return;
    }
    if (((u8*)lbl_8053AAF0)[0x60]) {
        fn_8030801C(context, i);
        return;
    }
    if (states[i][0xdc]) {
        fn_80303CE4(i);
        states[i][0xdc] = 0;
    }
    lbl_80506D78[i] += lbl_80541668;
    tu80301_fadeStep(i, owner, true);
    tu80301_fadeCounter(owner);
    if (((s32*)lbl_80506D58)[i] > 0) {
        fn_8030801C(context, i);
        ((u32*)lbl_80506D48)[i] = (((u32*)lbl_80506D48)[i] + 1) & 3;
        ((s32*)lbl_80506D58)[i]--;
        return;
    }
}
// Sends the player's next message, or the next part of a link transfer.
static inline void tu80301_sendMessages(s32 context, s32 i, s32 owner, u8 (*states)[0xe0]) {
    MsgEntry_80301CD0* entry = &MSG_QUEUE_OF(i)[lbl_80504A18[i]];
    s32 elsewhere = tu80301_isForOtherRoom(entry, owner);
    if (entry->f118 == 0 || elsewhere == 1) {
        if (lbl_8053AD20[i] == 1) {
            if (lbl_8053AD24[i] == 1) {
                if ((*(u32*)&states[i][0x60] >> 24) == 3) {
                    lbl_8053AD20[i] = 0;
                } else {
                    lbl_8053AD1C[i]++;
                    if (lbl_8053AD1C[i] > 40) {
                        lbl_8053AD14[i] = lbl_8053AD0C[i];
                        lbl_8053AD0C[i] = 0;
                        lbl_8053AD24[i] = 0;
                        lbl_8053AD28[i] = 1;
                        ((Packet_80301CD0*)PACKET_OF(i))->code = 10;
                        fn_803085A4(context, i);
                        tu80301_fillPacket(i);
                        tu80301_checksum(i);
                    } else {
                        fn_8030801C(context, i);
                    }
                }
            } else if (lbl_8053AD28[i] == 1) {
                ((Packet_80301CD0*)PACKET_OF(i))->code = 11;
                fn_803085A4(context, i);
                tu80301_fillPacket(i);
                tu80301_checksum(i);
            } else {
                fn_80307B58(context, i, 0);
            }
        } else {
            if (fn_8037F1E4(i) == 3 && tu80301_isPlayerOn(i)) {
                lbl_8053AD20[i] = 1;
                lbl_8053AD24[i] = 0;
                lbl_8053AD28[i] = 0;
                lbl_8053AD0C[i] = 0;
                fn_80307B58(context, i, 1);
                lbl_8053AD04[i] = 0;
            }
        }
        if (lbl_8053AD20[i] == 0) {
            if (lbl_8053ACD0 && tu80301_isPlayerOn(i)) fn_80306A94((void*)context, i);
            else fn_8030801C(context, i);
        }
        if (tu80301_isPlayerOn(i)) fn_802F53F4(*(u8**)(lbl_8053AB10 + 0x20), i, PACKET_OF(i));
    } else if (entry->f10c) {
        fn_8030801C(context, i);
        if ((*(u32*)&states[i][0x60] >> 24) == 2) {
            if ((u32)entry->f114 == 0xffffffff) lbl_8053ACD4[i] = 0;
            else if (entry->f114 == 0x2033000) lbl_8053ACE0[i] = 1;
            entry->f118 = 0;
            entry->f119 = 0;
            entry->f104 = 0;
            entry->text[0] = 0;
            do {
                lbl_80504A18[i]++;
                if (lbl_80504A18[i] >= 32) lbl_80504A18[i] = 0;
                if (lbl_80504A18[i] == lbl_80504A28[i]) break;
            } while (!MSG_QUEUE_OF(i)[lbl_80504A18[i]].f118);
        } else {
            entry->f10c--;
            if (entry->f10c == 0) {
                entry->f119 = 0;
                entry->f104 = 0;
            }
        }
    } else if (entry->f119 == 1) {
        ((Packet_80301CD0*)PACKET_OF(i))->code = 7;
        fn_803085A4(context, i);
        for (s32 n = 0; n < lbl_80541618[lbl_8053AD08] - 2; n++) {
            ((u32*)PACKET_OF(i))[n + 2] = MSG_WORDS_OF(i)[entry->f104++];
            if (entry->f104 >= entry->f100) {
                ((Packet_80301CD0*)PACKET_OF(i))->code = 8;
                entry->f10c = 60;
                break;
            }
        }
        tu80301_checksum(i);
    } else {
        ((Packet_80301CD0*)PACKET_OF(i))->code = 6;
        fn_803085A4(context, i);
        u16* text;
        if (entry->f114 == 0x600c000 || entry->f114 == 0x600e000) text = (u16*)fn_80403328(entry->text);
        else text = (u16*)lbl_8053AAF8->text->convert('????', entry->text);
        for (s32 n = 0; n < entry->f100; n++) {
            MSG_WORDS_OF(i)[n] = (text[n * 2] << 16) | text[n * 2 + 1];
        }
        ((u32*)PACKET_OF(i))[2] = tu80301_swapWord(entry->f11a);
        ((u32*)PACKET_OF(i))[3] = tu80301_swapWord(entry->f114);
        tu80301_checksum(i);
        entry->f104 = 0;
        entry->f119 = 1;
    }
    ((u32*)lbl_80506D48)[i] = (((u32*)lbl_80506D48)[i] + 1) & 3;
    if (lbl_8053AD20[i] == 0) lbl_8053AD04[i] = fn_80309A38(lbl_8053AD30, fn_8030AAF4(i));
}
extern "C" void fn_80304FB0(s32 param_1) {
    u8(*states)[0xe0] = tu80301_padStates();
    tu80301_countPads(states);
    for (s32 i = 0; i < 4; i++) {
        s32 owner = fn_8022EA0C(i);
        volatile s32 port = i;
        if (tu80301_isPadWaiting(i)) {
            if (lbl_8053ACD0 && tu80301_isPlayerOn(i)) {
                fn_80306A94((void*)param_1, i);
                fn_802F53F4(*(u8**)(lbl_8053AB10 + 0x20), i, PACKET_OF(i));
                lbl_80506D78[i] += lbl_80541668;
                tu80301_fadeStep(i, owner, false);
                tu80301_fadeCounter(owner);
            } else {
                fn_8030801C(param_1, i);
            }
            ((u32*)lbl_80506D48)[i] = (((u32*)lbl_80506D48)[i] + 1) & 3;
            continue;
        }
        if (!fn_8030A308(lbl_8053AD30, fn_8030AAF4(i))) {
            MsgEntry_80301CD0* current = &MSG_QUEUE_OF(i)[lbl_80504A18[i]];
            if (current->f118 == 1) {
                current->f119 = 0;
                current->f104 = 0;
                current->f10c = 0;
            } else if (lbl_8053AD20[i] == 1 && lbl_8053AD24[i] != 1) {
                if (lbl_8053AD28[i] == 1) {
                    lbl_8053AD0C[i] = lbl_8053AD14[i];
                    lbl_8053AD24[i] = 1;
                    lbl_8053AD1C[i] = 60;
                } else {
                    do {
                        LINK_DATA_OF(i)[lbl_8053AD0C[i]++] = fn_8037F0CC(i);
                    } while (fn_8037F1E4(i) == 3);
                    lbl_8053AD24[i] = 1;
                    lbl_8053AD1C[i] = 60;
                }
            }
            ((s32*)lbl_80506D58)[i] = 5;
            continue;
        }
        if (!lbl_8053AD34[i]) {
            if (fn_8030A308(lbl_8053AD30, fn_8030AAF4(i)) == 1 && lbl_8053ACD0 && tu80301_isPlayerOn(i) && fn_8023DE58(owner) >= 8)
                (*(u8**)(lbl_8053AB10 + 0x20))[i + 0x12c] = 1;
            continue;
        }
        if (((u8*)lbl_8053AAF0)[0x60]) {
            fn_8030801C(param_1, i);
            continue;
        }
        if (states[i][0xdc]) {
            fn_80303CE4(i);
            states[i][0xdc] = 0;
        }
        lbl_80506D78[i] += lbl_80541668;
        tu80301_fadeStep(i, owner, true);
        tu80301_fadeCounter(owner);
        if (((s32*)lbl_80506D58)[i] > 0) {
            fn_8030801C(param_1, i);
            ((u32*)lbl_80506D48)[i] = (((u32*)lbl_80506D48)[i] + 1) & 3;
            ((s32*)lbl_80506D58)[i]--;
            continue;
        }
        MsgEntry_80301CD0* entry = tu80301_currentMessage(i);
        s32 elsewhere = tu80301_isForOtherRoom(entry, owner);
        if (entry->f118 == 0 || elsewhere == 1) {
            if (lbl_8053AD20[i] == 1) {
                if (lbl_8053AD24[i] == 1) {
                    if ((*(u32*)&states[i][0x60] >> 24) == 3) {
                        lbl_8053AD20[i] = 0;
                    } else {
                        lbl_8053AD1C[i]++;
                        if (lbl_8053AD1C[i] > 40) {
                            lbl_8053AD14[i] = lbl_8053AD0C[i];
                            lbl_8053AD0C[i] = 0;
                            lbl_8053AD24[i] = 0;
                            lbl_8053AD28[i] = 1;
                            ((Packet_80301CD0*)PACKET_OF(i))->code = 10;
                            fn_803085A4(param_1, i);
                            tu80301_fillPacket(i);
                            tu80301_checksum(i);
                        } else {
                            fn_8030801C(param_1, i);
                        }
                    }
                } else if (lbl_8053AD28[i] == 1) {
                    ((Packet_80301CD0*)PACKET_OF(i))->code = 11;
                    fn_803085A4(param_1, i);
                    tu80301_fillPacket(i);
                    tu80301_checksum(i);
                } else {
                    fn_80307B58(param_1, i, 0);
                }
            } else {
                if (fn_8037F1E4(i) == 3 && tu80301_isPlayerOn(i)) {
                    lbl_8053AD20[i] = 1;
                    lbl_8053AD24[i] = 0;
                    lbl_8053AD28[i] = 0;
                    lbl_8053AD0C[i] = 0;
                    fn_80307B58(param_1, i, 1);
                    lbl_8053AD04[i] = 0;
                }
            }
            if (lbl_8053AD20[i] == 0) {
                if (lbl_8053ACD0 && tu80301_isPlayerOn(i)) fn_80306A94((void*)param_1, i);
                else fn_8030801C(param_1, i);
            }
            if (tu80301_isPlayerOn(i)) fn_802F53F4(*(u8**)(lbl_8053AB10 + 0x20), i, PACKET_OF(i));
        } else if (entry->f10c) {
            fn_8030801C(param_1, i);
            if ((*(u32*)&states[i][0x60] >> 24) == 2) {
                if ((u32)entry->f114 == 0xffffffff) lbl_8053ACD4[i] = 0;
                else if (entry->f114 == 0x2033000) lbl_8053ACE0[i] = 1;
                entry->f118 = 0;
                entry->f119 = 0;
                entry->f104 = 0;
                entry->text[0] = 0;
                do {
                    lbl_80504A18[i]++;
                    if (lbl_80504A18[i] >= 32) lbl_80504A18[i] = 0;
                    if (lbl_80504A18[i] == lbl_80504A28[i]) break;
                } while (!MSG_QUEUE_OF(i)[lbl_80504A18[i]].f118);
            } else {
                entry->f10c--;
                if (entry->f10c == 0) {
                    entry->f119 = 0;
                    entry->f104 = 0;
                }
            }
        } else if (entry->f119 == 1) {
            ((Packet_80301CD0*)PACKET_OF(i))->code = 7;
            fn_803085A4(param_1, i);
            for (s32 n = 0; n < lbl_80541618[lbl_8053AD08] - 2; n++) {
                s32 next = entry->f104;
                entry->f104 = next + 1;
                ((u32*)PACKET_OF(i))[n + 2] = MSG_WORDS_OF(i)[next];
                if (entry->f104 >= entry->f100) {
                    ((Packet_80301CD0*)PACKET_OF(i))->code = 8;
                    entry->f10c = 60;
                    break;
                }
            }
            tu80301_checksum(i);
        } else {
            ((Packet_80301CD0*)PACKET_OF(i))->code = 6;
            fn_803085A4(param_1, i);
            u16* text;
            if (entry->f114 == 0x600c000 || entry->f114 == 0x600e000) text = (u16*)fn_80403328(entry->text);
            else text = (u16*)lbl_8053AAF8->text->convert('????', entry->text);
            for (s32 n = 0; n < entry->f100; n++) {
                MSG_WORDS_OF(i)[n] = tu80301_joinHalves(text[n * 2], text[n * 2 + 1]);
            }
            ((u32*)PACKET_OF(i))[2] = tu80301_swapWord(entry->f11a);
            ((u32*)PACKET_OF(i))[3] = tu80301_swapWord(entry->f114);
            tu80301_checksum(i);
            entry->f104 = 0;
            entry->f119 = 1;
        }
        ((u32*)lbl_80506D48)[i] = (((u32*)lbl_80506D48)[i] + 1) & 3;
        if (lbl_8053AD20[i] == 0) lbl_8053AD04[i] = tu80301_padState(port);
    }
    fn_80304D64(param_1);
}
#pragma opt_common_subs reset

#pragma opt_propagation off
#pragma opt_common_subs off
extern "C" void fn_803064A8(void* p, const s32 argPlayer, const s32 argCount, const s32 argStart) {
    s32 v;
    s32 upper;
    u32 r21;
    Elem28_80301CD0* e;
    u8* q;
    u8* o;
    Elem28_80301CD0* base;
    s32 idx;
    s32 slot;
    s32 prio;
    s32 j;
    s32 start;
    start = argStart;
    idx = start;
    if (argCount == 0) {
        return;
    }
    slot = fn_8022EA0C(argPlayer);
    o = lbl_80506DE8 + argPlayer * 0x68 + start * 4;
    base = lbl_80505438[argPlayer];
    for (prio = 5; prio > 0; prio--) {
        e = base;
        q = o;
        for (j = 0; j < 40; j++, e++) {
            if (e->f24 == 0) {
                continue;
            }
            s32 t = fn_8023DE58(slot);
            if ((e->f8 != t && e->fc != argPlayer) || (*(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0xb && e->f23 == 0)) {
                e->f0 = 0;
                e->f25 = 1;
                continue;
            }
            if (e->f0 != prio && e->fc != argPlayer) {
                continue;
            }
            if (e->fc >= 0) {
                ((Out_803066F0*)(q + 0x18))->hi = ((u32)(int)e->f10) >> 8;
                ((Out_803066F0*)(q + 0x18))->b2 = (int)e->f10;
                ((Out_803066F0*)(q + 0x18))->b1 = (int)e->f14;
            } else {
                r21 = fn_8023D9B0(&e->f10, slot) & 0x1ff;
                u32 c = fn_8023D4F8(&e->f10, slot);
                if (r21 == 0x180 || c == 0xe0) {
                    e->f0 = 0;
                    e->f25 = 1;
                    continue;
                }
                ((Out_803066F0*)(q + 0x18))->hi = r21 >> 8;
                ((Out_803066F0*)(q + 0x18))->b2 = r21;
                ((Out_803066F0*)(q + 0x18))->b1 = c;
            }
            v = e->f1c;
            if (v > 0x3ff) {
                v -= 0x400;
                q[0x1b] = (((v >> 8) << 1) & 6U) | (q[0x1b] & ~6U);
                ((Out_803066F0*)(q + 0x18))->b0 = v;
                ((Out_803066F0*)(q + 0x18))->f20 = 2;
            } else {
                ((Out_803066F0*)(q + 0x18))->f1c = (upper = (u8)(v >> 8));
                ((Out_803066F0*)(q + 0x18))->b0 = v;
                ((Out_803066F0*)(q + 0x18))->f20 = e->f20;
            }
            ((Out_803066F0*)(q + 0x18))->f21 = e->f21;
            ((Out_803066F0*)(q + 0x18))->f22 = e->f22;
            e->f25 = 1;
            o += 4;
            q += 4;
            idx++;
            if (idx >= argCount) {
                return;
            }
        }
    }
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern u8 lbl_80506DE8[];
extern "C" s32 fn_8022EA0C(s32);
extern "C" s32 fn_8023DE58(s32);
extern "C" u32 fn_8023D9B0(void*, s32);
extern "C" u8 fn_8023D4F8(void*, s32);
extern "C" s32 fn_803066F0(void* p, s32 idx, s32 max) {
    Out_803066F0* out = (Out_803066F0*)(lbl_80506DE8 + idx * 0x68 + 0x18);
    s32 count = 0;
    s32 big = 0;
    s32 pl = fn_8022EA0C(idx);
    for (s32 prio = 5; prio >= 0; prio--) {
        Ent_803066F0* e = (Ent_803066F0*)((u8*)lbl_80504A38 + idx * 0x280);
        for (s32 i = 0; i < 16; i++, e++) {
            if (e->f24 != 1 || e->prio != prio) {
                continue;
            }
            if (e->f8 != fn_8023DE58(pl) || ((isMode11_803066F0((u8*)lbl_8053AAF8) || ((u8*)lbl_8053AAF8)[0x88] != 0) && e->f23 == 0)) {
                e->f25 = 1;
                continue;
            }
            u32 v = fn_8023D9B0(e->f10, pl) & 0x1ff;
            u32 w = (u8)fn_8023D4F8(e->f10, pl);
            if (v == 0x180 || w == 0xe0) {
                e->f25 = 1;
                continue;
            }
            if (e->f20 >= 4) {
                if (big >= 4) {
                    e->f25 = 1;
                    continue;
                }
                big++;
            }
            count++;
            out->hi = (u8)((s32)v >> 8);
            u8 d = e->f22;
            u8 b = e->f21;
            u8 a = e->f20;
            u32 c = e->f1c;
            out->b2 = v;
            out->b1 = w;
            out->f1c = c >> 8;
            e->f25 = 1;
            out->b0 = c;
            out->f20 = a;
            out->f21 = b;
            out->f22 = d;
            if (count >= max) {
                return count;
            }
            out++;
        }
    }
    return count;
}

extern "C" void fn_803068D0(Hdr_80301CD0* hdr) {
    if (hdr->count == 0) {
        return;
    }
    s32 side = hdr->side;
    Slot_80301CD0* base = (Slot_80301CD0*)(lbl_80506F88 + ((s32(*)(s32))fn_8022F340)(hdr->player) * 0x98);
    Slot_80301CD0* dst = base + side * 19;
    s32 kind = hdr->kind;
    u32* src = (u32*)hdr->slots;
    u32* out = (u32*)dst;
    s32 i;
    for (i = 0; lbl_80541618[kind] - 7 > i; i++) {
        *out++ = *src++;
    }
    for (; i < 19; i++) {
        dst[i].flag = 1;
        dst[i].f2 = 0x80;
    }
    Slot_80301CD0* other = base + (side ^ 1) * 19;
    for (i = 0; i < 19; i++) {
        if (other[i].type == 2 && ((other[i].idHi << 8) | other[i].id) < 0x45) {
            other[i].flag = 1;
            other[i].f2 = 0x80;
        }
    }
}

extern "C" u32 fn_802340A0(s32);
extern "C" u8 fn_8023F264(s32);
extern "C" u8 fn_8023188C(s32);
extern "C" void* GetPlayerPosition(s32);
extern "C" u8 fn_8022BC38(s32,s32,void*);
extern "C" u32 fn_8023D21C(s32,s32);
extern "C" u8 fn_8023CEAC(s32,s32);
extern "C" u32 fn_8023DAF4(s32,s32);
extern "C" u8 fn_8023D644(s32,s32);
extern "C" u32 fn_8023CBC0(s32);
extern "C" s32 fn_8022BECC();
extern "C" s8 fn_8023CA88(s32);
extern "C" u8 fn_8023EA28(s32);
extern "C" u8 fn_8023BCD4(s32);
extern "C" u32 fn_8023CE10(s32);
extern "C" u32 fn_8023CD74(s32);
extern "C" s32 fn_803066F0(void*,s32,s32);

extern "C" u64 fn_802D7AC4(void*,s32);
#pragma opt_lifetimes on
#pragma opt_propagation off
static inline void packetHeaderBits(u8* p,s32 owner,int player) {
    ((Ctl4_80301CD0*)(p+0xb))->y=fn_8023CE10(owner)>>5;
    Ctl4_80301CD0* header0=(Ctl4_80301CD0*)(p+0xb);
    header0->x=fn_8023CE10(owner)>>4;
    ((Ctl4_80301CD0*)(p+0xf))->y=fn_8023CE10(owner);
    Ctl4_80301CD0* header1=(Ctl4_80301CD0*)(p+0xf);
    ((Ctl4_80301CD0*)(p+0x13))->y=fn_8023CD74(owner)>>5;
    Ctl4_80301CD0* header2=(Ctl4_80301CD0*)(p+0x13);
    header2->x=fn_8023CD74(owner)>>4;
    ((Ctl4_80301CD0*)(p+0x17))->y=fn_8023CD74(owner);
    Ctl4_80301CD0* header3=(Ctl4_80301CD0*)(p+0x17);
    u8 active=0;
    if(fn_8037F1E4(player)>=1 && fn_8037F1E4(player)<=5) active=1;
    header1->x=active!=0;
    active=0;
    if(fn_8022F5B0(owner)) {
        s32 room=fn_8023DE58(owner);
        if(!fn_802D7804(fn_802D6A9C(),room,2)) active=1;
    }
    header3->x=active!=0;
}



extern "C" void fn_80306A94(void* ctx,int player) {
    if(((u8*)lbl_8053AAF8)[0x82] & (u8)(1<<player))
        ((Packet_80301CD0*)(lbl_80506DE8+player*0x68))->code=5;
    else ((Packet_80301CD0*)(lbl_80506DE8+player*0x68))->code=14;
    fn_803085A4((s32)ctx,player);
    s32 owner=fn_8022EA0C(player);
    u8* p=lbl_80506DE8+player*0x68;
    Hi_80301CD0* firstFlags=(Hi_80301CD0*)(p+1);
    for(s32 i=0;i<4;i++) {
        u32 slot=fn_802340A0(i);
        if(!fn_8023F264(i) || !fn_8023188C(i) || fn_8023DE58(owner)<8) goto empty;
        {
            if(fn_8022BC38(owner,fn_8023DE58(i),GetPlayerPosition(i))) goto valid;
            if(fn_8023DE58(owner)<=8 && fn_8023DE58(i)<=8) goto valid;
        }
empty:
        ((Ctl4_80301CD0*)(p+slot*4+0xb))->flag=1;
        p[slot*4+0xa]=0x80;
        p[slot*4+9]=0xe0;
        ((Ctl4_80301CD0*)(p+slot*4+0xb))->mode=0;
        p[slot*4+8]=0;
        goto nextPlayer;
valid:
        if(fn_8023DE58(i)<8) {
            firstFlags->y |=1<<slot;
            ((Ctl4_80301CD0*)(p+slot*4+0xb))->flag=fn_8023D21C(i,owner)>>8;
            p[slot*4+0xa]=fn_8023D21C(i,owner);
            p[slot*4+9]=fn_8023CEAC(i,owner);
        } else {
            ((Ctl4_80301CD0*)(p+slot*4+0xb))->flag=fn_8023DAF4(i,owner)>>8;
            p[slot*4+0xa]=fn_8023DAF4(i,owner);
            p[slot*4+9]=fn_8023D644(i,owner);
        }
        ((Ctl4_80301CD0*)(p+slot*4+0xb))->mode=fn_8023CBC0(i)>>8;
        p[slot*4+8]=fn_8023CBC0(i);
nextPlayer:;
    }
    if((((s32*)lbl_80506D48)[player]&1)==1) {
        Hi_80301CD0* flags7=(Hi_80301CD0*)(p+7);
        u8* state6=p+6;
        for(s32 i=0;i<4;i++) {
            u32 slot=fn_802340A0(i);
            s32 mask=fn_8022BECC()<<slot;
            u8 oldFlags=flags7->y;
            ((volatile Hi_80301CD0*)flags7)->y=oldFlags|mask;
            u8 state;
            u8* game=(u8*)lbl_8053AAF8;
            bool special;
            if(*(s32*)(game+0x4c)==11) special=true;
            else special=game[0x88]==2;
            if(special) state=3;
            else if(fn_8023CA88(slot)>0) {
                s32 room=fn_8023DE58(i);
                u16 flags=*(u16*)((u8*)fn_802D6A9C()+room*2+0x131b8);
                if(((flags>>12)&3)==0) state=3;
                else state=1;
            } else if(fn_8023EA28(i)) state=1;
            else state=0;
            *state6 |=state<<(slot*2);
            if(fn_8023BCD4(slot)<0xa0) flags7->lo |=1<<slot;
        }
    }
    packetHeaderBits(p,owner,player);
    tu80301_clearCtl(p,lbl_80541618[lbl_8053AD08]-7);
    s32 count=0;
    if(fn_8023F264(player)) count=fn_803066F0((void*)ctx,player,lbl_80541618[lbl_8053AD08]-7);
    if(fn_8023F264(player)) fn_803064A8((void*)ctx,player,lbl_80541618[lbl_8053AD08]-7-count,count);
    for(s32 end=lbl_80541618[lbl_8053AD08]-8;end>0;end--) {
        s32 i;
        u8* q=p;
        for(i=0;i<end;q+=4,i++) {
            s32 a=fn_803074A4(((Slot_80301CD0*)(q+0x18))->type,((Slot_80301CD0*)(q+0x18))->id | (((Slot_80301CD0*)(q+0x18))->idHi<<8));
            u8* nextSlot=p+(i+1)*4;
            s32 b=fn_803074A4(((Slot_80301CD0*)(nextSlot+0x18))->type,q[0x1c] | (((Slot_80301CD0*)(nextSlot+0x18))->idHi<<8));
            if(q[0x1d]!=0xe0 && (a<b || (a==b && q[0x19]<q[0x1d]))) {
                u32 tmp=*(u32*)(nextSlot+0x18);
                *(u32*)(nextSlot+0x18)=*(u32*)(q+0x18);
                *(u32*)(q+0x18)=tmp;
            }
        }
    }
    if((((s32*)lbl_80506D48)[player]&1)==0) {
        if(fn_8023DE58(owner)<8) {
            u32 word=fn_802D7AC4(fn_802D6A9C(),8)&0xffffffffULL;
            *(u32*)(p+lbl_80541618[lbl_8053AD08]*4-4)=tu80301_swapWord(word);
        } else {
            s32 room=fn_8023DE58(owner);
            u32 word=fn_802D7AC4(fn_802D6A9C(),room)&0xffffffffULL;
            *(u32*)(p+lbl_80541618[lbl_8053AD08]*4-4)=tu80301_swapWord(word);
        }
    } else {
        if(fn_8023DE58(owner)<8) {
            u32 word=fn_802D7AC4(fn_802D6A9C(),8)>>32;
            *(u32*)(p+lbl_80541618[lbl_8053AD08]*4-4)=tu80301_swapWord(word);
        } else {
            s32 room=fn_8023DE58(owner);
            u32 word=fn_802D7AC4(fn_802D6A9C(),room)>>32;
            *(u32*)(p+lbl_80541618[lbl_8053AD08]*4-4)=tu80301_swapWord(word);
        }
    }
    u32 sum=0;
    MsgEntry_80301CD0* entry=&((MsgEntry_80301CD0*)(lbl_804FBC18+player*0x2380))[lbl_80504A18[player]];
    if(entry->f118==0) {
        int i;
        u8* q;
        int limit;
        q=p+8;
        limit=lbl_80541618[lbl_8053AD08]*4;
        for(i=8;i<limit;i++) sum+=*q++;
    } else {
        int i;
        u8* q;
        int limit;
        q=p+8;
        limit=lbl_80541618[lbl_8053AD08]*4;
        for(i=8;i<limit;i++) sum+=*q++;
    }
    p[0]=sum;
}
#pragma opt_lifetimes reset
// fn_803074A4(a, b) - a range-dispatch classifier: returns a small
// integer code (-1, 0, 1, 2, 3, or 4) based on which named range `b`
// falls in, with the applicable range set selected by `a`.
extern "C" s32 fn_803074A4(s32 a, s32 b) {
	if (a == 2) {
		if (b >= 0x39 && b < 0x45) {
			return 4;
		}
		if (b >= 0x0 && b < 0x25) {
			return -1;
		}
		if (b >= 0x200) {
			return 1;
		}
		return 0;
	} else {
		if (a == 0 || a == 1) {
			if ((b >= 0xc0 && b < 0xd3) || (b >= 0x155 && b < 0x158)) {
				return 3;
			}
			if (b >= 0x37 && b < 0x41) {
				return 2;
			}
			if (b >= 0x3cd && b < 0x3ce) {
				return -1;
			}
			if (b >= 0x2a3 && b < 0x2aa) {
				return 4;
			}
			if (b >= 0x34c && b < 0x37c) {
				return 4;
			}
			if (a == 1) {
				return 1;
			}
			return 0;
		} else {
			return 0;
		}
	}
}

#pragma opt_propagation on
extern "C" s32 fn_803075AC(s32 caller, s32 room, const void* __restrict pos, s32 id, u8 on, s32 mode, s32 target, s32 kind, u8 b, u8 d) {
    Elem28_80301CD0* base;
    u8 k;
    s32 ok;
    s32 i;
    bool enabled;
    s32 n;
    s32 c;
    Elem28_80301CD0* e;

    if (room < 8 && room != -1) {
        return 0;
    }
    enabled=on!=0;
    k=kind;
    ok=0;
    for (i = 0; i < 4; i++) {
        s32 r = fn_8022EA0C(i);
        if (((*((u8*)lbl_8053AAF8 + 0x82)) & (u8)(1 << i)) == 0) {
            continue;
        }
        if (target != i && (target >= 0 || fn_8023DE58(r) != room)) {
            continue;
        }
        base = lbl_80505438[i];
        e=base;
        n = 0;
        for(;n<40;e++,n++) { if(e->f24==1 && e->f4==caller) break; }
        if (n < 40) {
            e->f8 = room;
            *(JGeometry::TVec3<f32>*)&e->f10 = *(const JGeometry::TVec3<f32>*)pos;
            ok = 1;
            e->f1c = id;
            e->f21 = enabled;
            e->f22 = b;
        } else {
            e = base;
            for (c = 0x28; c != 0; c--) {
                if (e->f24 == 0) {
                    e->f0 = mode;
                    e->f4 = caller;
                    e->f8 = room;
                    e->fc = target;
                    *(JGeometry::TVec3<f32>*)&e->f10 = *(JGeometry::TVec3<f32>*)pos;
                    ok = 1;
                    e->f1c = id;
                    e->f21 = enabled;
                    e->f20 = k;
                    e->f23 = d;
                    e->f22 = b;
                    e->f24 = 1;
                    break;
                }
                e++;
            }
        }
    }
    return ok;
}

#pragma opt_propagation on
extern "C" s32 fn_80307830(s32 caller, s32 room, const void* __restrict pos, s32 id, u8 on, u8 mode, u8 b, u8 kind) {
    s32 c;
    int k;
    int ok;
    s32 i;
    bool enabled;
    int n;
    register Elem28_80301CD0* base;
    Elem28_80301CD0* e;

    if (room < 8) {
        return 0;
    }
    enabled=on!=0;
    ok=0;
    k=(kind&3)|4;
    for (i = 0; i < 4; i++) {
        s32 r = fn_8022EA0C(i);
        if (((*((u8*)lbl_8053AAF8 + 0x82)) & (u8)(1 << i)) == 0) {
            continue;
        }
        if (fn_8023DE58(r) != room) {
            continue;
        }
        base = lbl_80504A38[i];
        e=base;
        n = 0;
        for(;n<16;e++,n++) { if(e->f24==1 && e->f4==caller) break; }
        if (n < 16) {
            e->f8 = room;
            *(JGeometry::TVec3<f32>*)&e->f10 = *(const JGeometry::TVec3<f32>*)pos;
            ok = 1;
            e->f1c = id;
            e->f21 = enabled;
            e->f22 = b;
        } else {
            e = base;
            for (c = 0x10; c != 0; c--) {
                if (e->f24 != 1) {
                    e->f4=caller;
                    e->f8=room;
                    *(JGeometry::TVec3<f32>*)&e->f10 = *(const JGeometry::TVec3<f32>*)pos;
                    e->f1c=id;
                    e->f24=1;
                    e->f0=1;
                    if(mode) {
                        if(kind==4) e->f20=3;
                        else e->f20=(s32)k;
                    } else e->f20=2;
                    e->f21=enabled;
                    e->f23=0;
                    e->f22=b;
                    ok=1;
                    break;
                }
                ++e;
            }
        }
    }
    return ok;
}
#pragma opt_propagation reset
// fn_80307AC8 - effect spawn dispatcher: ids below 0x45 go to the small
// effect table (fn_80307830), others to the generic effect spawner.
extern "C" s32 fn_80307830(s32 caller, s32 room, const void* pos, s32 id, u8 on, u8 a, u8 b, u8 kind);


extern "C" s32 fn_80307AC8(u32 caller, s32 room, void* pos, s32 id, s32 on, s32 b, s32 target) {
    if (b == 2) {
        b = 0;
        id += 0x200;
    }
    if (id < 0x45) {
        return fn_80307830(caller, room, pos, id, on != 0, 0, b != 0, 4);
    }
    return fn_803075AC(caller, room, pos, id + 0x400, on ? 1 : 0, 2, target, 0, b ? 1 : 0, 0);
}

extern "C" u16 fn_8037F0CC(s32);
extern "C" void fn_803085A4(s32, s32);
#pragma opt_common_subs off
#pragma opt_strength_reduction on
#pragma opt_lifetimes on
extern "C" void fn_80307B58(s32 unused, s32 player, u8 flag) {
    if (flag) {
        u8* rec = lbl_80506DE8 + player * 0x68;
        ((Packet_80301CD0*)rec)->code = 10;
    } else {
        u8* rec = lbl_80506DE8 + player * 0x68;
        ((Packet_80301CD0*)rec)->code = 11;
    }
    fn_803085A4(unused, player);
    s32 i;
    s32 start;
    s32 max = (lbl_80541618[lbl_8053AD08] - 2) * 2;
    start = lbl_8053AD0C[player];
    u16* data = (u16*)(lbl_805071E8 + player * 0x100);
    for (i = 0; i < max; ++i) {
        data[start + i] = fn_8037F0CC(player);
        if (fn_8037F1E4(player) != 3) {
            u8* rec = lbl_80506DE8 + player * 0x68;
            u8 code = 12;
            lbl_8053AD24[player] = 1;
            ++i;
            lbl_8053AD1C[player] = 0;
            ((Packet_80301CD0*)rec)->code = code;
            break;
        }
    }
    lbl_8053AD0C[player] += i;
    for (; i < max; ++i) {
        ((u16*)(lbl_805071E8 + player * 0x100))[start + i] = 0;
    }
    s32 limit = lbl_80541618[lbl_8053AD08] - 2;
    u8* rec = lbl_80506DE8 + player * 0x68;
    u16* words = (u16*)(lbl_805071E8 + player * 0x100);
    for (s32 n = 0; n < limit; n++) {
        u16* src = &words[start + n * 2];
        ((u32*)rec)[n + 2] = tu80301_swapWord(src[0] | (src[1] << 16));
    }
    u32 sum = 0;
    MsgEntry_80301CD0* e = &((MsgEntry_80301CD0*)(lbl_804FBC18 + player * 0x2380))[lbl_80504A18[player]];
    if (e->f118 == 0) {
        int b;
        u8* p;
        int limit;
        p = rec + 8;
        limit = lbl_80541618[lbl_8053AD08] * 4;
        for (b = 8; b < limit; ++b) sum += *p++;
    } else {
        int b;
        u8* p;
        int limit;
        p = rec + 8;
        limit = lbl_80541618[lbl_8053AD08] * 4;
        for (b = 8; b < limit; ++b) sum += *p++;
    }
    rec[0] = sum;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
extern "C" u8 fn_8022F5B0(s32);
extern "C" void fn_8030801C(s32 context, s32 playerIndex)
{
    // Build the default per-player GBA control packet and checksum its payload.
    u8* secondControl;
    u8* fourthControl;
    u8* packet;
    u8* unusedPacket;
    u8* unusedEntry;
    u8 messageInProgress;
    s32 linkedPlayer;
    int unusedCount;
    s32 unusedIndex;
    s32 unusedDone;
    s32 unusedSum;
    s32 unusedSlot;

    if (*((u8*)lbl_8053AAF0 + 0x78) >= 4) {
        s32 gameState = *(s32*)((u8*)lbl_8053AAF8 + 0x4c);
        if ((tu80301_isState7(gameState) & 0xff) || gameState == 0xb || gameState == 0xc) {
            ((Hi_80301CD0*)(lbl_80506DE8 + playerIndex * 0x68 + 3))->y = 9;
        } else {
            ((Hi_80301CD0*)(lbl_80506DE8 + playerIndex * 0x68 + 3))->y = 13;
        }
    } else {
        ((Hi_80301CD0*)(lbl_80506DE8 + playerIndex * 0x68 + 3))->y = 13;
    }
    fn_803085A4(context, playerIndex);
    packet = lbl_80506DE8 + playerIndex * 0x68;
    secondControl = packet + 0xf;
    fourthControl = packet + 0x17;
    ((Ctl4_80301CD0*)(packet + 0xb))->flag = 1;
    packet[0xa] = 0x80;
    packet[0x9] = 0xe0;
    ((Ctl4_80301CD0*)(packet + 0xb))->mode = 0;
    packet[0x8] = 0;
    ((Ctl4_80301CD0*)secondControl)->flag = 1;
    packet[0xe] = 0x80;
    packet[0xd] = 0xe0;
    ((Ctl4_80301CD0*)secondControl)->mode = 0;
    packet[0xc] = 0;
    ((Ctl4_80301CD0*)(packet + 0x13))->flag = 1;
    packet[0x12] = 0x80;
    packet[0x11] = 0xe0;
    ((Ctl4_80301CD0*)(packet + 0x13))->mode = 0;
    packet[0x10] = 0;
    ((Ctl4_80301CD0*)fourthControl)->flag = 1;
    packet[0x16] = 0x80;
    packet[0x15] = 0xe0;
    ((Ctl4_80301CD0*)fourthControl)->mode = 0;
    packet[0x14] = 0;
    ((Ctl4_80301CD0*)(packet + 0xb))->y = 0;
    ((Ctl4_80301CD0*)(packet + 0xb))->x = 0;
    ((Ctl4_80301CD0*)secondControl)->y = 0;
    ((Ctl4_80301CD0*)(packet + 0x13))->y = 0;
    ((Ctl4_80301CD0*)(packet + 0x13))->x = 0;
    ((Ctl4_80301CD0*)fourthControl)->y = 0;

    linkedPlayer = fn_8022EA0C(playerIndex);
    if (*((u8*)lbl_8053AAF0 + 0x78) >= 4) {
        messageInProgress = 0;
        if (fn_8037F1E4(playerIndex) >= 1 && fn_8037F1E4(playerIndex) <= 5) messageInProgress = 1;
        ((Ctl4_80301CD0*)secondControl)->x = messageInProgress != 0;
        if (lbl_8053ACD0 != 0 && (*((u8*)lbl_8053AAF8 + 0x82) & (u8)(1 << playerIndex))) {
            ((Ctl4_80301CD0*)fourthControl)->x = tu80301_roomVisible(linkedPlayer) != 0;
        } else {
            ((Ctl4_80301CD0*)fourthControl)->x = 0;
        }
    } else {
        ((Ctl4_80301CD0*)secondControl)->x = 0;
        ((Ctl4_80301CD0*)fourthControl)->x = 0;
    }

    tu80301_clearCtl(packet, lbl_80541618[lbl_8053AD08] - 7);

    MsgEntry_80301CD0* entry = &((MsgEntry_80301CD0*)(lbl_804FBC18 + playerIndex * 0x2380))[lbl_80504A18[playerIndex]];
    u32 checksum = 0;
    if (entry->f118 == 0) {
        int byteIndex;
        u8* payload;
        int packetEnd;
        payload = packet + 8;
        packetEnd = lbl_80541618[lbl_8053AD08] * 4;
        for (byteIndex = 8; byteIndex < packetEnd; byteIndex++) checksum += *payload++;
    } else {
        int byteIndex;
        u8* payload;
        int packetEnd;
        payload = packet + 8;
        packetEnd = lbl_80541618[lbl_8053AD08] * 4;
        for (byteIndex = 8; byteIndex < packetEnd; byteIndex++) checksum += *payload++;
    }
    packet[0] = checksum;
}

#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
extern "C" void fn_803085A4(s32 unused, s32 i)
{
    u8* e;
    Rec2_80301CD0* q2;
    Rec3_80301CD0* q3;
    Rec4b_80301CD0* p4;
    s32 i4;
    s32 off;
    s32 r26;
    s32 r25;
    s32 x;

    r25 = fn_8022EA0C(i);
    off = i * 0x68;
    (q3 = (Rec3_80301CD0*)((e = lbl_80506DE8 + off) + 3))->lo = lbl_8053AD08;
    q2 = (Rec2_80301CD0*)(e + 2);
    q2->c = r25;
    if (fn_8023DE58(r25) < 8) {
        q2->b = 0;
    } else {
        q2->b = fn_8023DE58(r25) - 7;
    }
    i4 = i * 4;
    q2->a = *(s32*)(lbl_80506D48 + i4);

    if (lbl_8053ACD0 != 0 && tu80301_isPlayerOn(i)) {
        if (*(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 9 || ((u8*)lbl_8053AAF8)[0x80] != 0 ||
            (lbl_8053ACD8[i] != 0 && (fn_8037F1E4(i) < 1 || fn_8037F1E4(i) > 5))) {
            q2->flag = 1;
        } else {
            q2->flag = 0;
        }
        q3->m = lbl_8053ACEC[i] > 1 ? lbl_8053ACE8[i] : (u8)0;
    } else {
        q2->flag = 1;
        q3->m = 0;
    }

    Nib_80301CD0* p1 = (Nib_80301CD0*)(e + 1);
    p1->hi = 0;
    p1->lo = 0;
    for (s32 j = 0; j < 4; j++) {
        p1->lo |= lbl_8053ACF8[j] << j;
    }
    p4 = (Rec4b_80301CD0*)(e + 4);
    *(u32*)p4 = 0;
    if (*(s32*)(lbl_80506D48 + i4) == 1) {
        ((Nib_80301CD0*)(e + 5))->hi = 0xf;
    }
    if (((u8*)lbl_8053AAF0)[0x78] < 4 || (((u8*)lbl_8053AAF8)[0x82] & (u8)(1 << i)) == 0) {
        goto end;
    }
    ((Rec4a_80301CD0*)p4)->lo = *(s32*)((u8*)lbl_80506D38 + i4);
    *(s32*)((u8*)lbl_80506D38 + i4) = 0;
    if (lbl_8053ACD0 == 0 && !fn_80379F84(lbl_8053AD68)) {
        goto chain2;
    }
    if ((*(s32*)(lbl_80506D48 + i4) & 1) == 0) {
        Rec6_80301CD0* p6;
        ((Rec5a_80301CD0*)(e + 5))->lo = *(s32*)((u8*)lbl_80529DEC + i4 + 0xd8);
        ((Rec4a_80301CD0*)p4)->hi = (u8)(*(s32*)((u8*)lbl_80529DEC + i4 + 0xc8) / 4 - 1);
        u8 lo6 = fn_8037EE8C(i);
        p6 = (Rec6_80301CD0*)(e + 6);
        p6->lo = lo6;
        u8* times = lbl_80529DEC;
        x = *(s32*)(times + i4 + 0xe8) + 5000;
        if (x > 14999) {
            x = 14999;
        } else if (x < 0) {
            x = 0;
        }
        lbl_80506DE8[off + 7] = (x >> 6) & 0xff;
        p6->hi = x & 0x3f;
    } else if (*(s32*)(lbl_80506D48 + i4) == 1) {
        u8* g = (u8*)lbl_8053AAF8;
        u8 g88 = g[0x88];
        BOOL t = *(s32*)(g + 0x4c) == 0xb ? TRUE : FALSE;
        u8* h = (u8*)lbl_8053AEC8;
        u8 cc;
        if (h != NULL && (h[0x40] == 1 || (u8)(h[0x40] - 3) <= 1 || h[0x40] == 6)) {
            cc = 1;
        } else {
            cc = 0;
        }
        p4->two = g88 | ((cc << 1) | t);
        ((Nib_80301CD0*)(e + 5))->hi = *(s32*)((u8*)lbl_80529DEC + i4 + 0xf8);
    }

chain2:
    if (lbl_8053ACD0 != 0) {
        if (*(s32*)(lbl_80506D48 + i4) == 2) {
            r25 = fn_8023DE58(r25);
            ((Rec5_80301CD0*)(e + 5))->flag = fn_802D7804(fn_802D6A9C(), r25, 1);
        } else if ((*(s32*)(lbl_80506D48 + i4) & 1) == 1) {
            if (fn_8023DE58(r25) >= 8) {
                bool blocked;
                if (*(s32*)((u8*)lbl_8053AAF8 + 0x4c) == 0xb) {
                    blocked = true;
                } else {
                    blocked = ((u8*)lbl_8053AAF8)[0x88] == 2;
                }
                if (!blocked) {
                    if (fn_8023BC38(r25) > 0) {
                        r26 = (fn_8023BC38(r25) + 59) / 60;
                        if (r26 > 11) {
                            r26 = 11;
                        }
                        r26 += 20;
                    } else {
                        if (fn_80236768(r25) > 0) {
                            r26 = (fn_80236768(r25) + 59) / 60;
                        } else if (fn_80236630(r25) > 0) {
                            r26 = (fn_80236630(r25) + 59) / 60;
                        } else if (fn_802366CC(r25) > 0) {
                            r26 = (fn_802366CC(r25) + 59) / 60;
                        } else {
                            r26 = (*(s32*)((u8*)fn_802D6A9C() + 0xc4) + 59) / 60;
                            if (*((u8*)fn_802D6A9C() + 0x131f0) == 0 || r26 > 5) {
                                r26 = 0;
                            }
                        }
                        if (r26 > 20) {
                            r26 = 20;
                        }
                    }
                    p4->flag = r26;
                    ((Nib_80301CD0*)(e + 5))->lo = (u8)(r26 >> 1);
                }
            }
            if (*(s32*)(lbl_80506D48 + i4) == 3) {
                Rec5_80301CD0* p5;
                r26 = fn_8023DE58(r25);
                if (fn_802D7804(fn_802D6A9C(), r26, 0xc)) {
                    r26 = fn_8023DE58(r25);
                    ((Rec5_80301CD0*)(e + 5))->two = (u32)((u16*)((u8*)fn_802D6A9C() + 0x131b8))[r26] >> 2;
                } else {
                    ((Rec5_80301CD0*)(e + 5))->two = (u8)fn_802351D8(r25) != 0;
                }
                r25 = fn_8023DE58(r25);
                p4->two = (u32)((u16*)((u8*)fn_802D6A9C() + 0x131b8))[r25] >> 12;
                u8 v = fn_80237060(i) - 1;
                p5 = (Rec5_80301CD0*)(e + 5);
                p5->b6 = v;
                if (!fn_802DEBF8() && !fn_802DEBA0()) {
                    p5->flag = 1;
                }
            }
        }
    }

    if (fn_80379F84(lbl_8053AD68)) {
        if (*(s32*)(lbl_80506D48 + i4) == 0) {
            ((Rec5_80301CD0*)(e + 5))->flag = 1;
        } else if (*(s32*)(lbl_80506D48 + i4) == 3) {
            ((Rec5_80301CD0*)(e + 5))->flag = 1;
        }
    }

end:
    lbl_8053ACDC[i] = 0;
}

extern void* lbl_804AA8B8[];
extern "C" void fn_80308D0C() {
    for (s32 i = 0; i < 4; i++) {
        for (int j = 0; j < 16; j++) {
            lbl_80504A38[i][j].f24 = 0;
            lbl_80504A38[i][j].f25 = 0;
            lbl_80504A38[i][j].f0 = 0;
            lbl_80504A38[i][j].f4 = -1;
        }
        for (int j = 0; j < 40; j++) {
            lbl_80505438[i][j].f24 = 0;
            lbl_80505438[i][j].f25 = 0;
            lbl_80505438[i][j].f0 = 0;
            lbl_80505438[i][j].f4 = -1;
            lbl_80505438[i][j].fc = -1;
        }
    }
}

extern "C" void fn_80308E90() {
    s32 i;
    for (i = 0; i < 4; i++) {
        Elem28_80301CD0* b = lbl_80505438[i];
        Elem28_80301CD0* a = lbl_80504A38[i];
        for (int j = 0; j < 16; j++) {
            a[j].f24 = 0;
            a[j].f25 = 0;
            a[j].f0 = 0;
            a[j].f4 = -1;
        }
        for (int j = 0; j < 40; j++) {
            b[j].f24 = 0;
            b[j].f25 = 0;
            b[j].f0 = 0;
            b[j].f4 = -1;
            b[j].fc = -1;
        }
    }
}

extern "C" void* fn_80309014(void* p, s16 how) {
    if (p != 0) {
        *(void**)p = lbl_804AA8B8;
        if (how > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern u8 lbl_8053AD00[4];
extern u8 lbl_8053AD04[4];
extern u8 lbl_8053AD28[4];
extern u8 lbl_8053ACFC[4];
extern "C" s32 fn_8030905C(s32 self) {
    int i;
    *(void**)self = lbl_804AA8B8;
    for (i = 0; i < 4; i++) {
        clearMessageQueue(&lbl_80504A18[i], &lbl_80504A28[i], (MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380));
        for (int k = 0; k < 0x2000; k++) {
            ((u32*)(lbl_804DBC18 + i * 0x8000))[k] = 0xCDCDCDCD;
        }
        lbl_8053AD00[i] = 0;
        ((u32*)lbl_80506D48)[i] = 0;
        ((u32*)lbl_80506D58)[i] = 5;
        fn_8030801C(self, i);
        lbl_8053ACD4[i] = 1;
        lbl_80506D38[i] = 0;
        lbl_8053ACD8[i] = 0;
        lbl_8053ACDC[i] = 0;
        lbl_8053ACE0[i] = 0;
        lbl_8053ACE4[i] = 0;
        ((u32*)lbl_80506D68)[i] = 0;
        Slot_80301CD0(*slots)[19] = &((Slot_80301CD0(*)[19])lbl_80506F88)[i * 2];
        for (int k = 0; k < 19; k++) {
            slots[0][k].flag = 1;
            slots[0][k].f2 = 0x80;
            slots[1][k].flag = 1;
            slots[1][k].f2 = 0x80;
        }
        ((u32*)lbl_80506D88)[i] = 0;
        ((u32*)lbl_80506D98)[i] = 0;
        lbl_8053ACE8[i] = 0;
        lbl_8053ACEC[i] = 0;
        lbl_8053ACF0[i] = 0;
        lbl_8053ACF8[i] = 0;
        lbl_8053ACFC[i] = 0;
        ((u32*)lbl_80506DD8)[i] = 0;
        lbl_80506DA8[i * 4] = 0;
        lbl_80506DB8[i * 4] = 0;
        lbl_80506DC8[i * 4] = 0;
        lbl_80506DA8[i * 4 + 1] = 0;
        lbl_80506DB8[i * 4 + 1] = 0;
        lbl_80506DC8[i * 4 + 1] = 0;
        lbl_80506DA8[i * 4 + 2] = 0;
        lbl_80506DB8[i * 4 + 2] = 0;
        lbl_80506DC8[i * 4 + 2] = 0;
        lbl_80506DA8[i * 4 + 3] = 0;
        lbl_80506DB8[i * 4 + 3] = 0;
        lbl_80506DC8[i * 4 + 3] = 0;
        for (int k = 0; k < 128; k++) {
            ((u16*)(lbl_805071E8 + i * 0x100))[k] = 0;
        }
        lbl_8053AD0C[i] = 0;
        lbl_8053AD14[i] = 0;
        lbl_8053AD1C[i] = 0;
        lbl_8053AD20[i] = 0;
        lbl_8053AD24[i] = 0;
        lbl_8053AD28[i] = 0;
        lbl_8053AD04[i] = 0;
    }
    lbl_8053AD08 = 0;
    return self;
}

// Shared JAudio pool __sinit (docs/game/sinit_pools.md).
#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown

#include "JSystem/JAudio/JASFakeMatchFSA.h"