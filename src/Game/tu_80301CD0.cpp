// TU 0x80301cd0-0x803099fc.
// Function bodies from EverydaySimpleDev/FSA-Decomp (CC0), commit 09725c3.
#include "Game/RegionalOffsets.h"
#include "Game/esd/types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "JSystem/JKernel/JKRFileLoader.h"
#include "Game/GbaSprite.h"
// Each string literal is its own .rodata object here (they're 4-byte aligned in the original).
#pragma pool_strings off
extern "C" u8 fn_8022F5B0(s32);
extern "C" void GbaLink_WritePacketHeader(s32,s32);

// ---- Per-player game state (indexed by GetLinkedOrOwnPlayerIndex(), the player slot) ----
extern "C" s32 GetLinkedOrOwnPlayerIndex();
extern "C" s32 PlayerIndexToPadChannel(s32 i);
extern "C" u8 Pad_IsGbaActive(void* pad, s32 i);
extern "C" s32 ResolveLinkedPlayerIndex(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u32 GetWorldPosScreenX(void*, s32);
extern "C" u8 GetWorldPosScreenY(void*, s32);
extern void* gPadState;
extern u8 lbl_80471208[];
extern u8* gGraphicsMgr;
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* prm);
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
extern u8 gPlayerFadeType[4];
extern u8 gPlayerFadePhase[4];
extern u8 gPlayerFadeLevel[4];
extern u8 gPlayerFadeDuration[4];
extern u8 lbl_8053ACF8[4];
extern u8 lbl_8053ACFC[4];
struct Game_80301CD0;
extern Game_80301CD0* gGameContext;
extern "C" void* GetAreaManager(void);
extern "C" u8 fn_802D7804(void* mgr, u32 id, u32 flags);
extern "C" u8 GbaLink_GetState(s32);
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
extern u8 gGbaPacketSizeIndex;
extern u8 lbl_8053ACD0;
extern u8 lbl_8053ACD8[4];
extern u8 lbl_8053ACDC[4];
extern void* lbl_8053AAF0;
extern void* gGameOver;
extern void* lbl_8053AD68;
extern u8 gGameSharedState[];
extern u8 gGbaLinkPackets[];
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
static Elem28_80301CD0 sGbaSmallSprites[4][16];
static Elem28_80301CD0 sGbaSprites[4][40];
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
static u8 gGbaLinkPackets[0x1A0];
static u8 lbl_80506F88[0x260];
static u8 gGbaLinkData[0x400];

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

static inline void clearMessageEntries(MsgEntry_80301CD0* entries) {
    for (int index = 0; index < 32; index++) {
        MsgEntry_80301CD0* entry = entries + index;
        entry->f118 = 0;
        entry->f119 = 0;
        entry->f104 = 0;
        entry->f100 = 0;
        entry->f114 = 0;
        entry->f108 = index;
        entry->f10c = 0;
        entry->text[0] = 0;
    }
}
extern u8 lbl_8053AD20[4];
extern const u8 gGbaPacketWordCounts[4];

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
extern Game_80301CD0* gGameContext;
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
    return (((u8*)gGameContext)[0x82] & (u8)(1 << i)) ? TRUE : FALSE;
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
        s32 room = GetPlayerRoom(owner);
        if (!fn_802D7804(GetAreaManager(), room, 2)) active = 1;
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

// Packet codes for a link transfer received from the GBA (Packet_80301CD0::code).
enum {
    GBA_PACKET_DATA_FIRST = 10, // first packet of a transfer
    GBA_PACKET_DATA_NEXT = 11,  // a following packet
    GBA_PACKET_DATA_LAST = 12   // the transfer ended in this packet
};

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
extern "C" void DrawPlayerSprite(u8*, s32, s32, s32, u8);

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

// One bubble pass over the first n + 1 player indices.
static inline void tu80301_sortPass(s32* p, s32 n, const PlayerRow_80301CD0* row, s32 slot) {
    s32 mask = row->mask;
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


static inline s32 tu80301_slotRank(const Slot_80301CD0* slot) {
    return fn_803074A4(slot->type, slot->id | (slot->idHi << 8));
}

extern "C" u8 fn_80301CD0(void* p) {
    s32 i = GetLinkedOrOwnPlayerIndex();
    if (gPlayerFadeType[i] != 0 &&
        (gPlayerFadePhase[i] < 2 || (gPlayerFadePhase[i] == 2 && gPlayerFadeLevel[i] < 0x10))) {
        return 1;
    }
    return 0;
}

extern "C" u8 fn_80301D30(s32 i) {
    if (gPlayerFadePhase[i] > 1) {
        return gPlayerFadeType[i];
    }
    return 0;
}

extern "C" u8 fn_8023ED8C(s32 p);
extern "C" s32 fn_8023ECF0(s32 p);
// Ends a player's screen fade: clears it at once if fully faded back, otherwise
// sends it to the fade-out phase (0xff), then does the same for the player it is
// linked to when that player leads its own link group.
extern "C" void ResetPlayerFade(s32 player) {
    s32 slot = ((s32 (*)(s32))GetLinkedOrOwnPlayerIndex)(player);
    if (gPlayerFadeLevel[slot] == 0) {
        gPlayerFadeType[slot] = 0;
        gPlayerFadePhase[slot] = 0;
        gPlayerFadeDuration[slot] = 0;
    } else {
        gPlayerFadePhase[slot] = 0xff;
    }
    lbl_8053ACF8[player] = 0;
    if (fn_8023ED8C(player)) {
        s32 linked = fn_8023ECF0(player);
        if (linked == ResolveLinkedPlayerIndex(linked)) {
            ResetPlayerFade(linked);
        }
    }
}

extern "C" void fn_803020C8(s32 a, s32 b, s32 c, u8 d) {
    s32 slot = GetLinkedOrOwnPlayerIndex();
    if ((((u8*)gGameContext)[0x82] & (u8)(1 << slot)) == 0) {
        return;
    }
    if (b < 8) {
        if (c < 8) {
            gPlayerFadeType[slot] = 0;
        } else if (c == 8 || fn_802D7804(GetAreaManager(), c, 1) != 0) {
            gPlayerFadeType[slot] = 1;
        } else {
            gPlayerFadeType[slot] = 3;
        }
    } else if (b == 8 || fn_802D7804(GetAreaManager(), b, 1) != 0) {
        if (c < 8) {
            gPlayerFadeType[slot] = 3;
            lbl_8053ACF8[a] = 1;
        } else if (c == 8 || fn_802D7804(GetAreaManager(), c, 1) != 0) {
            gPlayerFadeType[slot] = 2;
        } else {
            gPlayerFadeType[slot] = 2;
            lbl_8053ACF8[a] = 1;
        }
    } else {
        if (c < 8) {
            gPlayerFadeType[slot] = 3;
        } else if (c == 8 || fn_802D7804(GetAreaManager(), c, 1) != 0) {
            gPlayerFadeType[slot] = 1;
        } else {
            gPlayerFadeType[slot] = 2;
        }
    }
    ((s32*)lbl_80506D88)[slot] = b;
    ((s32*)lbl_80506D98)[slot] = c;
    switch (d) {
    case 0:
        gPlayerFadeDuration[slot] = 0;
        break;
    case 2:
        gPlayerFadeDuration[slot] = 0x5a;
        break;
    default:
        gPlayerFadeDuration[slot] = 0x14;
        break;
    }
}

extern "C" void fn_80302F9C(u8*, u8, u8, f32);
#pragma opt_common_subs on
#pragma opt_propagation off
extern "C" void fn_803022C4(const PlayerRow_80301CD0* row, s32 slot, u8 a0In, u8 m0) {
    u8 a0 = a0In;
    s32 order[4];
    s32* p;
    s32* first;
    s32 ref;
    s32 x;
    s32 y;
    s32 n;
    s32 count;
    s32* cur;
    const f32* angles;
    order[0] = 0;
    order[1] = 1;
    order[2] = 2;
    order[3] = 3;
    first = order;
    cur = (s32*)((u8*)order + 12);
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
    count = 3;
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

    angles = lbl_80506D78;
    while (left >= 0 || right >= 0 || count >= 0) {
        s32 rank = count >= 0 ? tu80301_rank(row->mask, slot, *cur) : 0xff;
        s32 leftRank = left >= 0 ? tu80301_slotRank(&lists->left[left]) : 0xff;
        s32 rightRank = right >= 0 ? tu80301_slotRank(&lists->right[right]) : 0xff;
        if (right >= 0 &&
            (count < 0 || rightRank < rank ||
             (rightRank == rank && row->slots[*cur].f1 >= lists->right[right].f1)) &&
            (left < 0 || leftRank > rightRank ||
             (leftRank == rightRank && lists->left[left].f1 >= lists->right[right].f1))) {
            if (rightRank >= 2) {
                fn_80302F9C((u8*)&lists->right[right], a0, m0, angles[slot]);
            }
            for (right--; right >= 0; right--) {
                if (lists->right[right].flag != 1 || lists->right[right].f2 != 0x80) break;
            }
        } else if (left >= 0 &&
                   (count < 0 || leftRank < rank ||
                    (leftRank == rank && row->slots[*cur].f1 >= lists->left[left].f1))) {
            if (leftRank >= 2) {
                fn_80302F9C((u8*)&lists->left[left], a0, m0, angles[slot]);
            }
            for (left--; left >= 0; left--) {
                if (lists->left[left].flag != 1 || lists->left[left].f2 != 0x80) break;
            }
        } else {
            if (tu80301_rank(row->mask, slot, *cur) >= 2) {
                DrawPlayerSprite((u8*)&row->slots[*cur], slot, *cur, row->mask, a0);
            }
            cur--;
            count--;
        }
    }
}
// Draws a player's sprites that go behind the room's, with the players' among them by rank and y.
extern "C" void fn_8030275C(const PlayerRow_80301CD0* row, s32 slot, u8 a0, u8 m0) {
    struct RankHelper {
        static inline s32 get(s32 mask, s32 player, s32 index) {
            return (((mask >> index) & 1) != ((mask >> ((s32*)lbl_80506DD8)[player]) & 1)) ? -1 : lbl_80506DA8[player * 4 + index];
        }
        static inline s32 select(int count, const s32* order, const PlayerRow_80301CD0* row, s32 slot) {
            return count >= 0 ? get(row->mask, slot, order[count]) : 0xff;
        }
    };
    s32 order[4];
    s32* p;
    s32* __restrict first;
    s32 ref;
    s32 x;
    s32 y;
    s32 n;

    s32 leftRank;
    s32 rightRank;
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
    int count = 3;
    Slot_80301CD0* sprite;
    Slot_80301CD0* last = &lists->left[18];
    for (sprite = last; left >= 0; sprite--, left--) {
        if (sprite->flag != 1 || sprite->f2 != 0x80) break;
    }
    for (; right >= 0; last--, right--) {
        if (last[19].flag != 1 || last[19].f2 != 0x80) break;
    }
    const f32* angles;
    if (row->count <= 1) {
        m0 = 1;
    }

    angles = lbl_80506D78;
    while (left >= 0 || right >= 0 || count >= 0) {
        s32 rank = RankHelper::select(count, order, row, slot);
        if (left >= 0) {
            leftRank = tu80301_slotRank(&lists->left[left]);
        } else {
            leftRank = 0xff;
        }
        rightRank = right >= 0 ? tu80301_slotRank(&lists->right[right]) : 0xff;
        if (right >= 0 &&
            (count < 0 || rightRank < rank ||
             (rightRank == rank && row->slots[order[count]].f1 >= lists->right[right].f1)) &&
            (left < 0 || leftRank > rightRank ||
             (leftRank == rightRank && lists->left[left].f1 >= lists->right[right].f1))) {
            if (rightRank >= 2) {
                right = 0;
            } else {
                fn_80302F9C((u8*)&lists->right[right], a0, m0, angles[slot]);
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
                fn_80302F9C((u8*)&lists->left[left], a0, m0, angles[slot]);
            }
            left--;
            for (; left >= 0; left--) {
                if (lists->left[left].flag != 1 || lists->left[left].f2 != 0x80) break;
            }
        } else {
            if (RankHelper::get(row->mask, slot, order[count]) >= 2) {
                count = 0;
            } else {
                DrawPlayerSprite((u8*)&row->slots[order[count]], slot, order[count], row->mask, a0);
            }
            count--;
        }
    }
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
// Draws one player's "player_sob.bin" sprite at its screen position (x 0x180 / y 0xe0 = hidden),
// tinted when it is the player's own colour, squashed while its shrink counter runs.
extern "C" void DrawPlayerSprite(u8* __restrict sprite, s32 player, s32 index, s32 mask, u8 onTop) {
    u8* shrink;
    s32 off;
    s32 x;
    s32 y;
    s32 id;
    DrawRec rec;
    f32 mtx[3][4];
    f32 pos[3];
    Slot_80301CD0* slot = (Slot_80301CD0*)sprite;
    u8 flags = sprite[3];
    x = ((flags & 1) << 8) | slot->f2;
    y = slot->f1;
    if (x != 0x180 && y != 0xe0 && (shrink = lbl_8053ACFC)[(u32)index] < 17) {
        // 9-bit x and 8-bit y wrap to negative off the left/top edge.
        if (x >= 0x180) x |= -0x100;
        if (y >= 0xe0) y |= -0x100;
        off = player * 4;
        id = slot->id | (slot->idHi << 8);
        if (lbl_80506DC8[off + index] != 0) ((u8*)&rec.w10)[3] = 0xa0;
        if ((((u8)mask >> index) & 1) != 0) {
            for (int i = 0; i < 16; i++) rec.ids[i] = 7;
        } else rec.ids[7] = index + 12;
        if (fn_80237060(index) >= 2) rec.ids[10] = 6;
        f32 fy;
        f32 fx;
        fx = x;
        fy = y;
        pos[0] = fx;
        pos[1] = fy;
        pos[2] = 0.0f;
        u32 frame = shrink[index];
        if (frame != 0) {
            f32 step = 0.0625f;
            PSMTXScale(mtx, 1.0f - 0.75f * (f32)frame * step, 1.0f, (f32)frame * step + 1.0f);
        } else if (lbl_80506DB8[off + index] == 1) PSMTXScale(mtx, 1.0f, 1.0f, 0.5f);
        else PSMTXScale(mtx, 1.0f, 1.0f, 1.0f);
        rec.b2c = 0;
        rec.b26 = 0;
        rec.b2d = 0;
        if (onTop == 0) rec.w34 = 2;
        rec.b1f = 0;
        rec.w38 = 0;
        rec.w18 = mtx;
        void* loader = *(void**)((u8*)gGameContext + GAME_UI_ARCHIVE);
        void* res = ((JKRFileLoader*)loader)->getResource(0x534f4220, "player_sob.bin");
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, res, id, 1.0f, 1.0f, &rec);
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
        void* obj = *(void**)((u8*)gGameContext + GAME_UI_ARCHIVE);
        void* res = ((JKRFileLoader*)obj)->getResource(0x534F4220, "enemy_both2_sob.bin");
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, res, id, 1.0f, 1.0f, &rec);
    } else if (slot->type == 2) {
        void* obj = *(void**)((u8*)gGameContext + GAME_UI_ARCHIVE);
        void* res = ((JKRFileLoader*)obj)->getResource(0x534F4220, "enemy_both_sob.bin");
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, res, id, 1.0f, 1.0f, &rec);
    } else {
        if (slot->type & 4) {
            rec.ids[7] = (slot->type & 3) + 0xc;
        }
        void* obj = *(void**)((u8*)gGameContext + GAME_UI_ARCHIVE);
        void* res = ((JKRFileLoader*)obj)->getResource(0x534F4220, "player_sob.bin");
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), pos, res, id, 1.0f, 1.0f, &rec);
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
    s32 i = GetLinkedOrOwnPlayerIndex();
    u8 r = Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i));
    if (r) {
        r = tu80301_changed(i);
        if (!r) {
            r = lbl_8053ACD4[i];
        }
    }
    return r;
}

extern "C" void fn_803037D4(void* p, u32 v) {
    s32 i = GetLinkedOrOwnPlayerIndex();
    if (v > lbl_80506D38[i]) {
        lbl_80506D38[i] = v;
    }
}

extern "C" u8 fn_8030381C(void* p) {
    s32 i = GetLinkedOrOwnPlayerIndex();
    if ((u8)Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i))) {
        return lbl_8053ACE0[i];
    }
    return 0;
}

extern "C" s32 fn_80403284(const char*);
// Queues file `str` for sending to player i's GBA, loaded at GBA address `color`
// (`b`: compressed); what fn_80304C10 does out of line.
static inline u8 tu80301_pushText(s32 i, const char* str, u32 color, u8 b, s32 id) {
    if (str == NULL) {
        return 0;
    }
    if (!Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i))) {
        return 0;
    }
    MsgEntry_80301CD0* e = &((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380))[lbl_80504A28[i]];
    e->f104 = 0;
    s32 len;
    if (color == 0x600C000 || color == 0x600E000) {
        len = fn_80403284(str);
    } else {
        const char* text = (*(TextCall_80301CD0**)((u8*)gGameContext + GAME_UI_ARCHIVE))->convert('????', str);
        len = (*(TextCall_80301CD0**)((u8*)gGameContext + GAME_UI_ARCHIVE))->measure(text);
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
extern "C" const char* GetStageTypeName(char*);
extern "C" const char* GetStageVariantName(char*);
extern "C" u8 fn_80304C10(s32 i, char* str, u32 color, u8 b, s32 id);
extern u8 lbl_80471208[];
extern u8 gGbaStageFilesQueued[4];
// Queue the current stage's files for sending to player `player`'s GBA (background tiles, GBA
// palette and the stage variant's object tiles, each with its GBA load address), then mark that
// player's stage files as queued.
extern "C" void GbaLink_QueueStageFiles(s32 player) {
    char fileName[0x20];
    char paletteName[0x20];

    const char* stageType = GetStageTypeName((char*)GetAreaManager());
    if (stageType[0] != 'c') {
        sprintf(fileName, "bg_%s_sch.szs", stageType);
        tu80301_pushText(player, fileName, 0x6000000, 1, 0);
    } else {
        tu80301_pushText(player, "bg_c2_sch.szs", 0x6000000, 1, 0);
    }
    sprintf(paletteName, "bg_%s_gb_scl.szs", stageType);
    tu80301_pushText(player, paletteName, 0x5000001, 1, 0);
    sprintf(fileName, "gb_ch_obj_tr_sch%s.szs", GetStageVariantName((char*)GetAreaManager()));
    tu80301_pushText(player, fileName, 0x6017000, 1, 0);
    gGbaStageFilesQueued[player] = 1;
}

extern "C" s32 fn_801365A8();
extern "C" void fn_80303CE4(s32 i) {
    int j;
    lbl_80506D38[i] = 0;
    lbl_8053ACE0[i] = 0;
    gGbaStageFilesQueued[i] = 0;
    lbl_8053ACD4[i] = 1;
    ((u32*)lbl_80506D88)[i] = 0;
    ((u32*)lbl_80506D98)[i] = 0;
    gPlayerFadeType[i] = 0;
    gPlayerFadePhase[i] = 0;
    gPlayerFadeLevel[i] = 0;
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
extern "C" void* GetAreaManager();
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
    s32 i = GetLinkedOrOwnPlayerIndex();
    char* str = fn_802D8128(GetAreaManager(), id);
    if (str == NULL) {
        return 0;
    }
    if (!Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i))) {
        return 0;
    }
    tu80301_pushMsg(i, str, id, 0x600C000);
    return 1;
}

extern "C" u8 fn_80304B00(void* p, s32 id) {
    s32 i = GetLinkedOrOwnPlayerIndex();
    char* str = fn_802D8228(GetAreaManager(), id);
    if (str == NULL) {
        return 0;
    }
    if (!Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i))) {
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
    u8 pad0[GAME_UI_ARCHIVE];
    TextMgr_80301CD0* text;
};
extern Game_80301CD0* gGameContext;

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
    return *(s32*)((u8*)gGameContext + 0x4c) == m;
}
static inline u8 isMode11b_803066F0(u8* g) {
    u8 r = isMode_803066F0(11);
    return r;
}

extern "C" u8 fn_80304C10(s32 i, char* str, u32 color, u8 b, s32 id) {
    if (str == NULL) {
        return 0;
    }
    if (!Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i))) {
        return 0;
    }
    MsgEntry_80301CD0* e = &((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380))[lbl_80504A28[i]];
    e->f104 = 0;
    s32 len;
    if (color == 0x600C000 || color == 0x600E000) {
        len = fn_80403284(str);
    } else {
        len = gGameContext->text->measure(gGameContext->text->convert('????', str));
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

// Raise active sprite priorities and defer removal of regular sprites until their priority reaches zero.
extern "C" void GbaSprite_UpdateSlots(s32 unused = 0) {
    // Age active sprites and defer removal of regular sprites until their priority reaches zero.
    GbaSpriteEntry* sprite;
    for (s32 port = 0; port < 4; port++) {
        sprite = (GbaSpriteEntry*)sGbaSmallSprites[port];
        for (int slot = 0; slot < GBA_SMALL_SPRITE_COUNT; slot++) {
            if (sprite->unk_0x25 == 1) {
                sprite->active = 0;
                sprite->unk_0x25 = 0;
                sprite->handle = -1;
            } else if (sprite->active == 1 && sprite->priority < 5) {
                sprite->priority++;
            }
            sprite++;
        }
        sprite = (GbaSpriteEntry*)sGbaSprites[port];
        for (int slot = 0; slot < (int)(sizeof(sGbaSprites[port]) / sizeof(*sprite)); slot++) {
            if (sprite->unk_0x25 == 1 && sprite->priority == 0) {
                sprite->active = 0;
                sprite->unk_0x25 = 0;
                sprite->handle = -1;
                sprite->target = -1;
            } else if (sprite->unk_0x25 == 1) {
                sprite->target = -1;
                sprite->priority = 0;
            } else if (sprite->active == 1 && sprite->priority < 5) {
                sprite->priority++;
            }
            sprite++;
        }
    }
}

extern u8 lbl_804DB798[4][0xe0];
extern f64 lbl_80541668;
extern u8 lbl_8053AD04[4],lbl_8053AD28[4],lbl_8053AD34[4];
extern volatile u8 gGbaLinkDone[4],gGbaLinkTimer[4];
// The link transfer's read position and length.
extern volatile u16 gGbaLinkReadPos[4];
extern volatile u16 gGbaLinkLength[4];
extern "C" s32 AnimTable_IsField0xe0LessThan3(void*,s32);
extern "C" u8 fn_8022F64C(s32);
extern "C" void fn_802F53F4(u8*,s32,u8*);
extern "C" u16 GbaLink_ReadWord(s32);
extern "C" void fn_80303CE4(s32);
extern "C" void GbaLink_ReceiveChunk(s32,s32,u8);
extern "C" u8 fn_80309A38(void*,s32);
extern "C" u8* fn_80403328(const char*);
static inline void tu80301_fadeStep(s32 i,s32 owner,bool advance) {
    switch(gPlayerFadePhase[i]) {
    case 0:
        if(gPlayerFadeType[i]){gPlayerFadeLevel[i]=0;gPlayerFadePhase[i]++;}
        break;
    case 1:
        gPlayerFadeLevel[i]++;
        if((gPlayerFadeType[i]==1&&fn_8022F64C(owner))||(gPlayerFadeType[i]!=1&&gPlayerFadeLevel[i]>=gPlayerFadeDuration[i])){
            gPlayerFadeLevel[i]=0;gPlayerFadePhase[i]++;
        }
        break;
    case 2:
        if(gPlayerFadeType[i]==1){if(gPlayerFadeLevel[i]<31)gPlayerFadeLevel[i]++;else if(advance)gPlayerFadePhase[i]++;}
        else{if(gPlayerFadeLevel[i]<16)gPlayerFadeLevel[i]++;else if(advance)gPlayerFadePhase[i]++;}
        break;
    case 3:
        if(advance){if(gPlayerFadeLevel[i])gPlayerFadeLevel[i]--;break;}
    default:
        if(advance){gPlayerFadeType[i]=0;gPlayerFadePhase[i]=0;gPlayerFadeLevel[i]=0;gPlayerFadeDuration[i]=0;}
        else if(gPlayerFadeLevel[i]==0){gPlayerFadeType[i]=0;gPlayerFadePhase[i]=0;gPlayerFadeDuration[i]=0;}
        else gPlayerFadeLevel[i]--;
    }
}
static inline void tu80301_fadeCounter(s32 owner) {
    if(lbl_8053ACF8[owner]){if(lbl_8053ACFC[owner]<17)lbl_8053ACFC[owner]++;}
    else lbl_8053ACFC[owner]=0;
}

// A player's packet, link data, message words and message queue.
#define PACKET_OF(player) (gGbaLinkPackets + (player) * 0x68)
#define LINK_DATA_OF(player) ((volatile u16*)(gGbaLinkData + (player) * 0x100))
#define MSG_WORDS_OF(player) ((u32*)(lbl_804DBC18 + (player) * 0x8000))
#define MSG_QUEUE_OF(player) ((MsgEntry_80301CD0*)(lbl_804FBC18 + (player) * 0x2380))

// Fills the packet's payload with the player's next link words, zero-padded.
static inline void tu80301_fillPacket(s32 i) {
    s32 n;
    s32 limit = gGbaPacketWordCounts[gGbaPacketSizeIndex] - 2;
    for (n = 0; n < limit; n++) {
        u32 high = LINK_DATA_OF(i)[gGbaLinkReadPos[i] + 1];
        u32 low = LINK_DATA_OF(i)[gGbaLinkReadPos[i]];
        u32 word = (high << 16) | low;
        ((u32*)PACKET_OF(i))[n + 2] = tu80301_swapWord(word);
        gGbaLinkReadPos[i] += 2;
        if (gGbaLinkReadPos[i] >= gGbaLinkLength[i]) {
            gGbaLinkDone[i] = 1;
            gGbaLinkTimer[i] = 0;
            ((Packet_80301CD0*)PACKET_OF(i))->code = 12;
            n++;
            break;
        }
    }
    for (; n < limit; n++) ((u32*)PACKET_OF(i))[n + 2] = 0;
}

// The message at the head of a player's queue.
static inline MsgEntry_80301CD0* tu80301_currentMessage(s32 player) {
    return &MSG_QUEUE_OF(player)[lbl_80504A18[player]];
}
// Whether a message meant for a room was queued for another room than the player's.
static inline s32 tu80301_isForOtherRoom(MsgEntry_80301CD0* entry, s32 owner) {
    if (entry->f118 == 1 && entry->f104 == 0 && (entry->f114 == 0x600c000 || entry->f114 == 0x600e000) &&
        entry->f110 != GetPlayerRoom(owner)) {
        return 1;
    }
    return 0;
}
static inline u8 tu80301_isPadWaiting(s32 player) {
    return AnimTable_IsField0xe0LessThan3(gPadState, PlayerIndexToPadChannel(player));
}
static inline void tu80301_countActivePads(u8* state) {
    gGbaPacketSizeIndex = 0;
    for (s32 k = 0; k < 4; k++, state += 0xe0) {
        if (state[0xd8] || state[0xd9]) gGbaPacketSizeIndex++;
    }
    if (gGbaPacketSizeIndex) gGbaPacketSizeIndex = (gGbaPacketSizeIndex - 1) & 3;
}
static inline u8 tu80301_padState(s32 player) {
    return fn_80309A38(gPadState, PlayerIndexToPadChannel(player));
}

// Sums the packet's payload into its first byte.
static inline void tu80301_checksum(s32 i) {
    u32 sum = 0;
    if (MSG_QUEUE_OF(i)[lbl_80504A18[i]].f118 == 0) {
        int limit;
        u8* q;
        int b;
        q = PACKET_OF(i) + 8;
        limit = gGbaPacketWordCounts[gGbaPacketSizeIndex] * 4;
        for (b = 8; b < limit; b++) sum += *q++;
    } else {
        int limit;
        u8* q;
        int b;
        q = PACKET_OF(i) + 8;
        limit = gGbaPacketWordCounts[gGbaPacketSizeIndex] * 4;
        for (b = 8; b < limit; b++) sum += *q++;
    }
    PACKET_OF(i)[0] = sum;
}
extern "C" void fn_8030801C(s32 param_1, s32 i);
extern "C" void fn_80306A94(void* ctx, s32 player);
#pragma opt_common_subs on
extern "C" void fn_80304FB0(s32 param_1) {
    struct GbaPacket68 {
        u8 checksum;
        u8 f1;
        u8 f2;
        u8 code : 4;
        u8 rest : 4;
        u8 pad4[4];
        u32 words[0x60 / 4];
    };
    struct Local {
        static void fillPacket(s32 i) {
            s32 n;
            s32 limit = gGbaPacketWordCounts[gGbaPacketSizeIndex] - 2;
            for (n = 0; n < limit; n++) {
                u32 high = LINK_DATA_OF(i)[gGbaLinkReadPos[i] + 1];
                u32 low = LINK_DATA_OF(i)[gGbaLinkReadPos[i]];
                u32 word = (high << 16) | low;
                ((GbaPacket68*)gGbaLinkPackets)[i].words[n] = tu80301_swapWord(word);
                gGbaLinkReadPos[i] += 2;
                if (gGbaLinkReadPos[i] >= gGbaLinkLength[i]) {
                    gGbaLinkDone[i] = 1;
                    gGbaLinkTimer[i] = 0;
                    ((GbaPacket68*)gGbaLinkPackets)[i].code = 12;
                    n++;
                    break;
                }
            }
            for (; n < limit; n++) ((GbaPacket68*)gGbaLinkPackets)[i].words[n] = 0;
        }
        static void checksum(s32 i) {
            u32 sum = 0;
            if (MSG_QUEUE_OF(i)[lbl_80504A18[i]].f118 == 0) {
                int limit;
                u8* q;
                int b;
                q = (u8*)((GbaPacket68*)gGbaLinkPackets)[i].words;
                limit = gGbaPacketWordCounts[gGbaPacketSizeIndex] * 4;
                for (b = 8; b < limit; b++) sum += *q++;
            } else {
                int limit;
                u8* q;
                int b;
                q = (u8*)((GbaPacket68*)gGbaLinkPackets)[i].words;
                limit = gGbaPacketWordCounts[gGbaPacketSizeIndex] * 4;
                for (b = 8; b < limit; b++) sum += *q++;
            }
            ((GbaPacket68*)gGbaLinkPackets)[i].checksum = sum;
        }
    };
    u32* words;
    gGbaPacketSizeIndex = 0;
    for (s32 k = 0; k < 4; k++) {
        if (lbl_804DB798[k][0xd8] || lbl_804DB798[k][0xd9]) gGbaPacketSizeIndex++;
    }
    if (gGbaPacketSizeIndex) gGbaPacketSizeIndex = (gGbaPacketSizeIndex - 1) & 3;
    s32 i;
    for (i = 0; i < 4; i++) {
        s32 owner = ResolveLinkedPlayerIndex(i);
        volatile s32 port = i;
        if (tu80301_isPadWaiting(i)) {
            if (lbl_8053ACD0 && tu80301_isPlayerOn(i)) {
                fn_80306A94((void*)param_1, i);
                fn_802F53F4(*(u8**)(gGraphicsMgr + 0x20), i, (u8*)&((GbaPacket68*)gGbaLinkPackets)[i]);
                lbl_80506D78[i] += lbl_80541668;
                tu80301_fadeStep(i, owner, false);
                tu80301_fadeCounter(owner);
            } else {
                fn_8030801C(param_1, i);
            }
            ((u32*)lbl_80506D48)[i] = (((u32*)lbl_80506D48)[i] + 1) & 3;
            continue;
        }
        if (!Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i))) {
            MsgEntry_80301CD0* current = &MSG_QUEUE_OF(i)[lbl_80504A18[i]];
            if (current->f118 == 1) {
                current->f119 = 0;
                current->f104 = 0;
                current->f10c = 0;
            } else if (lbl_8053AD20[i] == 1 && gGbaLinkDone[i] != 1) {
                if (lbl_8053AD28[i] == 1) {
                    gGbaLinkReadPos[i] = gGbaLinkLength[i];
                    gGbaLinkDone[i] = 1;
                    gGbaLinkTimer[i] = 60;
                } else {
                    do {
                        LINK_DATA_OF(i)[gGbaLinkReadPos[i]++] = GbaLink_ReadWord(i);
                    } while (GbaLink_GetState(i) == 3);
                    gGbaLinkDone[i] = 1;
                    gGbaLinkTimer[i] = 60;
                }
            }
            ((s32*)lbl_80506D58)[i] = 5;
            continue;
        }
        if (!lbl_8053AD34[i]) {
            if (Pad_IsGbaActive(gPadState, PlayerIndexToPadChannel(i)) == 1 && lbl_8053ACD0 && tu80301_isPlayerOn(i) && GetPlayerRoom(owner) >= 8)
                (*(u8**)(gGraphicsMgr + 0x20))[i + 0x12c] = 1;
            continue;
        }
        if (((u8*)lbl_8053AAF0)[0x60]) {
            fn_8030801C(param_1, i);
            continue;
        }
        if (lbl_804DB798[i][0xdc]) {
            fn_80303CE4(i);
            lbl_804DB798[i][0xdc] = 0;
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
                if (gGbaLinkDone[i] == 1) {
                    if ((*(u32*)&lbl_804DB798[i][0x60] >> 24) == 3) {
                        lbl_8053AD20[i] = 0;
                    } else {
                        gGbaLinkTimer[i]++;
                        if (gGbaLinkTimer[i] > 40) {
                            gGbaLinkLength[i] = gGbaLinkReadPos[i];
                            gGbaLinkReadPos[i] = 0;
                            gGbaLinkDone[i] = 0;
                            lbl_8053AD28[i] = 1;
                            ((GbaPacket68*)gGbaLinkPackets)[i].code = 10;
                            GbaLink_WritePacketHeader(param_1, i);
                            Local::fillPacket(i);
                            Local::checksum(i);
                        } else {
                            fn_8030801C(param_1, i);
                        }
                    }
                } else if (lbl_8053AD28[i] == 1) {
                    ((GbaPacket68*)gGbaLinkPackets)[i].code = 11;
                    GbaLink_WritePacketHeader(param_1, i);
                    Local::fillPacket(i);
                    Local::checksum(i);
                } else {
                    GbaLink_ReceiveChunk(param_1, i, 0);
                }
            } else {
                if (GbaLink_GetState(i) == 3 && tu80301_isPlayerOn(i)) {
                    lbl_8053AD20[i] = 1;
                    gGbaLinkDone[i] = 0;
                    lbl_8053AD28[i] = 0;
                    gGbaLinkReadPos[i] = 0;
                    GbaLink_ReceiveChunk(param_1, i, 1);
                    lbl_8053AD04[i] = 0;
                }
            }
            if (lbl_8053AD20[i] == 0) {
                if (lbl_8053ACD0 && tu80301_isPlayerOn(i)) fn_80306A94((void*)param_1, i);
                else fn_8030801C(param_1, i);
            }
            if (tu80301_isPlayerOn(i)) fn_802F53F4(*(u8**)(gGraphicsMgr + 0x20), i, (u8*)&((GbaPacket68*)gGbaLinkPackets)[i]);
        } else if (entry->f10c) {
            fn_8030801C(param_1, i);
            if ((*(u32*)&lbl_804DB798[i][0x60] >> 24) == 2) {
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
            ((GbaPacket68*)gGbaLinkPackets)[i].code = 7;
            GbaLink_WritePacketHeader(param_1, i);
            s32 n;
            for (n = 0; n < gGbaPacketWordCounts[gGbaPacketSizeIndex] - 2; n++) {
                u32 word = MSG_WORDS_OF(i)[entry->f104];
                entry->f104++;
                ((GbaPacket68*)gGbaLinkPackets)[i].words[n] = word;
                if (entry->f104 >= entry->f100) {
                    ((GbaPacket68*)gGbaLinkPackets)[i].code = 8;
                    entry->f10c = 60;
                    break;
                }
            }
            Local::checksum(i);
        } else {
            ((GbaPacket68*)gGbaLinkPackets)[i].code = 6;
            GbaLink_WritePacketHeader(param_1, i);
            const u16* text;
            if (entry->f114 == 0x600c000 || entry->f114 == 0x600e000) text = (u16*)fn_80403328(entry->text);
            else text = (u16*)gGameContext->text->convert('????', entry->text);
            words = MSG_WORDS_OF(i);
            for (s32 n = 0; n < entry->f100; n++) {
                u32 hi = text[0];
                u32 lo = text[1];
                text += 2;
                words[n] = (hi << 16) | lo;
            }
            ((GbaPacket68*)gGbaLinkPackets)[i].words[0] = tu80301_swapWord(entry->f11a);
            ((GbaPacket68*)gGbaLinkPackets)[i].words[1] = tu80301_swapWord(entry->f114);
            Local::checksum(i);
            entry->f104 = 0;
            entry->f119 = 1;
        }
        ((u32*)lbl_80506D48)[i] = (((u32*)lbl_80506D48)[i] + 1) & 3;
        if (lbl_8053AD20[i] == 0) lbl_8053AD04[i] = tu80301_padState(port);
    }
    GbaSprite_UpdateSlots(param_1);
}
#pragma opt_common_subs reset

#pragma opt_propagation off
#pragma opt_common_subs off
// Packs active GBA sprites for `player` from sGbaSprites into gGbaLinkPackets
// in descending priority order (5..1), converting world positions to GBA screen
// coordinates and encoding 4-byte OAM packet entries until `maxCount` slots are filled.
extern "C" void GbaLink_PackSprites(void* unusedCtx, const s32 player, const s32 maxCount, const s32 startSlot) {
    enum {
        PACKET_STRIDE = 0x68,
        PACKET_SPRITE_OFFSET = 0x18,
        MAX_SPRITES = 40,
        MAX_PRIORITY = 5,
        OFFSCREEN_X = 0x180,
        OFFSCREEN_Y = 0xe0,
        ALT_BANK_TILE_BASE = 0x400,
        ALT_BANK_PALETTE = 2,
        CTX_OFF_MODE = 0x4c,
        GAME_MODE_11 = 0xb
    };
    s32 tileId;
    s32 tileHi;
    u32 screenX;
    Elem28_80301CD0* sprite;
    u8* writePtr;
    u8* packetPtr;
    Elem28_80301CD0* spriteBase;
    s32 written;
    s32 linkedPlayer;
    s32 prio;
    s32 spriteIdx;
    s32 start;
    start = startSlot;
    written = start;
    if (maxCount == 0) {
        return;
    }
    linkedPlayer = ResolveLinkedPlayerIndex(player);
    packetPtr = gGbaLinkPackets + player * PACKET_STRIDE + start * 4;
    spriteBase = sGbaSprites[player];
    for (prio = MAX_PRIORITY; prio > 0; prio--) {
        sprite = spriteBase;
        writePtr = packetPtr;
        for (spriteIdx = 0; spriteIdx < MAX_SPRITES; spriteIdx++, sprite++) {
            if (sprite->f24 == 0) {
                continue;
            }
            s32 playerRoom = GetPlayerRoom(linkedPlayer);
            if ((sprite->f8 != playerRoom && sprite->fc != player) || (*(s32*)((u8*)gGameContext + CTX_OFF_MODE) == GAME_MODE_11 && sprite->f23 == 0)) {
                sprite->f0 = 0;
                sprite->f25 = 1;
                continue;
            }
            if (sprite->f0 != prio && sprite->fc != player) {
                continue;
            }
            if (sprite->fc >= 0) {
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->hi = ((u32)(int)sprite->f10) >> 8;
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->b2 = (int)sprite->f10;
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->b1 = (int)sprite->f14;
            } else {
                screenX = GetWorldPosScreenX(&sprite->f10, linkedPlayer) & 0x1ff;
                u32 screenY = GetWorldPosScreenY(&sprite->f10, linkedPlayer);
                if (screenX == OFFSCREEN_X || screenY == OFFSCREEN_Y) {
                    sprite->f0 = 0;
                    sprite->f25 = 1;
                    continue;
                }
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->hi = screenX >> 8;
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->b2 = screenX;
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->b1 = screenY;
            }
            tileId = sprite->f1c;
            if (tileId > ALT_BANK_TILE_BASE - 1) {
                tileId -= ALT_BANK_TILE_BASE;
                writePtr[PACKET_SPRITE_OFFSET + 3] = (((tileId >> 8) << 1) & 6U) | (writePtr[PACKET_SPRITE_OFFSET + 3] & ~6U);
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->b0 = tileId;
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->f20 = ALT_BANK_PALETTE;
            } else {
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->f1c = (tileHi = (u8)(tileId >> 8));
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->b0 = tileId;
                ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->f20 = sprite->f20;
            }
            ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->f21 = sprite->f21;
            ((Out_803066F0*)(writePtr + PACKET_SPRITE_OFFSET))->f22 = sprite->f22;
            sprite->f25 = 1;
            packetPtr += 4;
            writePtr += 4;
            written++;
            if (written >= maxCount) {
                return;
            }
        }
    }
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
extern u8 gGbaLinkPackets[];
extern "C" s32 ResolveLinkedPlayerIndex(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u32 GetWorldPosScreenX(void*, s32);
extern "C" u8 GetWorldPosScreenY(void*, s32);
static inline void setOutPalette_803066F0(Out_803066F0* out, u8 pal) {
    out->f20 = pal;
}
static inline void setOutFlipX_803066F0(Out_803066F0* out, u8 flipX) {
    out->f21 = flipX;
}
static inline void setOutFlipY_803066F0(Out_803066F0* out, u8 flipY) {
    out->f22 = flipY;
}
static inline void setOutChar_803066F0(Out_803066F0* out, u32 tile) {
    out->f1c = tile >> 8;
    out->b0 = tile;
}
static inline void setOutPos_803066F0(Out_803066F0* out, u32 x, u32 y) {
    out->hi = (u8)((s32)x >> 8);
    out->b2 = x;
    out->b1 = y;
}
extern "C" s32 fn_803066F0(void* p, s32 idx, s32 max) {
    Out_803066F0* out = (Out_803066F0*)(gGbaLinkPackets + idx * 0x68 + 0x18);
    s32 count = 0;
    s32 big = 0;
    s32 pl = ResolveLinkedPlayerIndex(idx);
    for (s32 prio = 5; prio >= 0; prio--) {
        Ent_803066F0* e = (Ent_803066F0*)((u8*)sGbaSmallSprites + idx * 0x280);
        for (s32 i = 0; i < 16; i++) {
            if (e->f24 == 1 && e->prio == prio) {
                if (e->f8 == GetPlayerRoom(pl)) {
                    u8 m = isMode11b_803066F0((u8*)gGameContext);
                    if (!((m || ((u8*)gGameContext)[0x88] != 0) && e->f23 == 0)) {
                        goto ok;
                    }
                }
                e->f25 = 1;
                e++;
                continue;
            ok:
                u32 v = GetWorldPosScreenX(e->f10, pl) & 0x1ff;
                u32 w = (u8)GetWorldPosScreenY(e->f10, pl);
                if (v == 0x180 || w == 0xe0) {
                    e->f25 = 1;
                    e++;
                    continue;
                }
                if (e->f20 >= 4) {
                    if (big >= 4) {
                        e->f25 = 1;
                        e++;
                        continue;
                    }
                    big++;
                }
                setOutPos_803066F0(out, v, w);
                setOutChar_803066F0(out, e->f1c);
                setOutPalette_803066F0(out, e->f20);
                setOutFlipX_803066F0(out, e->f21);
                setOutFlipY_803066F0(out, e->f22);
                e->f25 = 1;
                if (++count >= max) {
                    return count;
                }
                out++;
            }
            e++;
        }
    }
    return count;
}

extern "C" void fn_803068D0(Hdr_80301CD0* hdr) {
    if (!hdr->count) {
        return;
    }
    s32 side = hdr->side;
    Slot_80301CD0* base = (Slot_80301CD0*)(lbl_80506F88 + ((s32(*)(s32))GetLinkedOrOwnPlayerIndex)(hdr->player) * 0x98);
    u32 kind;
    Slot_80301CD0* dst = base + side * 19;
    kind = hdr->kind;
    u32* src = (u32*)hdr->slots;
    u32* out = (u32*)dst;
    s32 i = 0;
    u32 index;
    while (index = 0, index += kind, i < gGbaPacketWordCounts[index] - 7) {
        *out++ = *src++;
        i++;
    }
    for (; i < 19; i++) {
        dst[i].flag = 1;
        dst[i].f2 = 0x80;
    }
    Slot_80301CD0* other = base + (side ^ 1) * 19;
    for (s32 j = 0; j < 19; j++) {
        if (other[j].type == 2 && ((other[j].idHi << 8) | other[j].id) < 0x45) {
            other[j].flag = 1;
            other[j].f2 = 0x80;
        }
    }
}

extern "C" u32 fn_802340A0(s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" u8 fn_8023188C(s32);
extern "C" void* GetPlayerPosition(s32);
extern "C" u8 fn_8022BC38(s32,s32,void*);
extern "C" u32 GetPlayerScreenX(s32,s32);
extern "C" u8 GetPlayerScreenY(s32,s32);
extern "C" u32 GetPlayerOffsetScreenX(s32,s32);
extern "C" u8 GetPlayerOffsetScreenY(s32,s32);
extern "C" u32 fn_8023CBC0(s32);
extern "C" s32 fn_8022BECC();
extern "C" s8 GetPlayerDrawLayer(s32);
extern "C" u8 Player_IsBeingCarried(s32);
extern "C" u8 GetPlayerDrawAlpha(s32);
extern "C" u32 fn_8023CE10(s32);
extern "C" u32 fn_8023CD74(s32);
extern "C" s32 fn_803066F0(void*,s32,s32);

extern "C" u64 fn_802D7AC4(void*,s32);
#pragma opt_propagation on
extern "C" void fn_80306A94(void* ctx,s32 player) {
    if(((u8*)gGameContext)[0x82] & (u8)(1<<player))
        ((Packet_80301CD0*)(gGbaLinkPackets+player*0x68))->code=5;
    else ((Packet_80301CD0*)(gGbaLinkPackets+player*0x68))->code=14;
    GbaLink_WritePacketHeader((s32)ctx,player);
    u8* p;
    int offset;
    s32 owner=ResolveLinkedPlayerIndex(player);
    p=gGbaLinkPackets+player*0x68;
    for(s32 i=0;i<4;i++) {
        u32 slot=fn_802340A0(i);
        if(!Player_IsEnabled(i) || !fn_8023188C(i) || GetPlayerRoom(owner)<8) goto empty;
        {
            if(fn_8022BC38(owner,GetPlayerRoom(i),GetPlayerPosition(i))) goto valid;
            if(GetPlayerRoom(owner)<=8 && GetPlayerRoom(i)<=8) goto valid;
        }
empty:
        ((Ctl4_80301CD0*)(p+slot*4+0xb))->flag=1;
        p[slot*4+0xa]=0x80;
        p[slot*4+9]=0xe0;
        ((Ctl4_80301CD0*)(p+slot*4+0xb))->mode=0;
        p[slot*4+8]=0;
        goto nextPlayer;
valid:
        if(GetPlayerRoom(i)<8) {
            ((Hi_80301CD0*)(gGbaLinkPackets+player*0x68+1))->y |= 1<<slot;
            ((Ctl4_80301CD0*)(p+slot*4+0xb))->flag=GetPlayerScreenX(i,owner)>>8;
            p[slot*4+0xa]=GetPlayerScreenX(i,owner);
            p[slot*4+9]=GetPlayerScreenY(i,owner);
        } else {
            ((Ctl4_80301CD0*)(p+slot*4+0xb))->flag=GetPlayerOffsetScreenX(i,owner)>>8;
            p[slot*4+0xa]=GetPlayerOffsetScreenX(i,owner);
            p[slot*4+9]=GetPlayerOffsetScreenY(i,owner);
        }
        ((Ctl4_80301CD0*)(p+slot*4+0xb))->mode=fn_8023CBC0(i)>>8;
        p[slot*4+8]=fn_8023CBC0(i);
nextPlayer:;
    }
    offset=player<<2;
    s32* modes=(s32*)lbl_80506D48;
    if((*(s32*)((u8*)modes+offset)&1)==1) {
        for(s32 i=0;i<4;i++) {
            u32 slot=fn_802340A0(i);
            s32 mask=fn_8022BECC()<<slot;
            u8 oldFlags=((Hi_80301CD0*)(gGbaLinkPackets+player*0x68+7))->y;
            ((volatile Hi_80301CD0*)(gGbaLinkPackets+player*0x68+7))->y=oldFlags|mask;
            u8 state;
            u8* game=(u8*)gGameContext;
            bool special;
            if(*(s32*)(game+0x4c)==11) special=true;
            else special=game[0x88]==2;
            if(special) state=3;
            else if(GetPlayerDrawLayer(slot)>0) {
                s32 room=GetPlayerRoom(i);
                u16 flags=*(u16*)((u8*)GetAreaManager()+room*2+0x131b8);
                if(((flags>>12)&3)==0) state=3;
                else state=1;
            } else if(Player_IsBeingCarried(i)) state=1;
            else state=0;
            gGbaLinkPackets[player*0x68+6] |= state<<(slot*2);
            if(GetPlayerDrawAlpha(slot)<0xa0) ((Hi_80301CD0*)(gGbaLinkPackets+player*0x68+7))->lo |= 1<<slot;
        }
    }
    ((Ctl4_80301CD0*)(gGbaLinkPackets+player*0x68+0xb))->y=fn_8023CE10(owner)>>5;
    ((Ctl4_80301CD0*)(gGbaLinkPackets+player*0x68+0xb))->x=fn_8023CE10(owner)>>4;
    ((Ctl4_80301CD0*)(gGbaLinkPackets+player*0x68+0xf))->y=fn_8023CE10(owner);
    ((Ctl4_80301CD0*)(gGbaLinkPackets+player*0x68+0x13))->y=fn_8023CD74(owner)>>5;
    ((Ctl4_80301CD0*)(gGbaLinkPackets+player*0x68+0x13))->x=fn_8023CD74(owner)>>4;
    ((Ctl4_80301CD0*)(gGbaLinkPackets+player*0x68+0x17))->y=fn_8023CD74(owner);
    {
        u8 active=0;
        if(GbaLink_GetState(player)>=1 && GbaLink_GetState(player)<=5) active=1;
        ((Ctl4_80301CD0*)(gGbaLinkPackets+player*0x68+0xf))->x=active!=0;
    }
    {
        s32 room;
        u8 enabled=0;
        if(fn_8022F5B0(owner) && (room=GetPlayerRoom(owner),!fn_802D7804(GetAreaManager(),room,2))) enabled=1;
        ((Ctl4_80301CD0*)(gGbaLinkPackets+player*0x68+0x17))->x=enabled!=0;
    }
    tu80301_clearCtl(p,gGbaPacketWordCounts[gGbaPacketSizeIndex]-7);
    s32 count=0;
    if(Player_IsEnabled(player)) count=fn_803066F0((void*)ctx,player,gGbaPacketWordCounts[gGbaPacketSizeIndex]-7);
    if(Player_IsEnabled(player)) GbaLink_PackSprites((void*)ctx,player,gGbaPacketWordCounts[gGbaPacketSizeIndex]-7-count,count);
    for(s32 end=gGbaPacketWordCounts[gGbaPacketSizeIndex]-8;end>0;end--) {
        s32 i;
        u8* q=p;
        for(i=0;i<end;q+=4,i++) {
            s32 a=fn_803074A4(((Slot_80301CD0*)(q+0x18))->type,((Slot_80301CD0*)(q+0x18))->id | (((Slot_80301CD0*)(q+0x18))->idHi<<8));
            u8* nextSlot=p+(i+1)*4;
            s32 b=fn_803074A4(((Slot_80301CD0*)(nextSlot+0x18))->type,q[0x1c] | (((Slot_80301CD0*)(nextSlot+0x18))->idHi<<8));
            if(q[0x1d]!=0xe0 && (a<b || (a==b && q[0x19]<q[0x1d]))) {
                u32* pb=(u32*)(nextSlot+0x18);
                u32 tmp=*(u32*)(q+0x18);
                u32 other=*pb;
                *pb=tmp;
                *(u32*)(q+0x18)=other;
            }
        }
    }
    if((*(s32*)((u8*)modes+offset)&1)==0) {
        if(GetPlayerRoom(owner)<8) {
            u32 word=fn_802D7AC4(GetAreaManager(),8)&0xffffffffULL;
            *(u32*)(p+gGbaPacketWordCounts[gGbaPacketSizeIndex]*4-4)=tu80301_swapWord(word);
        } else {
            s32 room=GetPlayerRoom(owner);
            u32 word=fn_802D7AC4(GetAreaManager(),room)&0xffffffffULL;
            *(u32*)(p+gGbaPacketWordCounts[gGbaPacketSizeIndex]*4-4)=tu80301_swapWord(word);
        }
    } else {
        if(GetPlayerRoom(owner)<8) {
            u32 word=fn_802D7AC4(GetAreaManager(),8)>>32;
            *(u32*)(p+gGbaPacketWordCounts[gGbaPacketSizeIndex]*4-4)=tu80301_swapWord(word);
        } else {
            s32 room=GetPlayerRoom(owner);
            u32 word=fn_802D7AC4(GetAreaManager(),room)>>32;
            *(u32*)(p+gGbaPacketWordCounts[gGbaPacketSizeIndex]*4-4)=tu80301_swapWord(word);
        }
    }
    u32 sum=0;
    MsgEntry_80301CD0* entry=&((MsgEntry_80301CD0*)(lbl_804FBC18+player*0x2380))[*(s32*)((u8*)lbl_80504A18+offset)];
    if(entry->f118==0) {
        int i;
        u8* q;
        int limit;
        q=p+8;
        limit=gGbaPacketWordCounts[gGbaPacketSizeIndex]*4;
        for(i=8;i<limit;i++) sum+=*q++;
    } else {
        int i;
        u8* q;
        int limit;
        q=p+8;
        limit=gGbaPacketWordCounts[gGbaPacketSizeIndex]*4;
        for(i=8;i<limit;i++) sum+=*q++;
    }
    p[0]=sum;
}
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
// Update an actor's GBA sprite entry or claim a free slot (out of 40) on each matching player's GBA.
// Runs for GBA rooms (>= 8) or screen-space sprites (room == -1 with targetPort >= 0); returns 1 if synced.
extern "C" s32 Actor_SyncSpriteToGba(s32 handle, s32 room, const void* __restrict pos, s32 frame, u8 flipX, s32 priority, s32 targetPort, s32 palette, u8 flipY, u8 showInSpecialMode) {
    enum {
        GBA_SPRITE_SLOT_COUNT = 40,
        GBA_FIRST_ROOM = 8,
        GBA_PLAYER_COUNT = 4
    };
    Elem28_80301CD0* base;
    u8 spritePalette;
    s32 synced;
    s32 port;
    bool flippedX;
    s32 slot;
    s32 remaining;
    Elem28_80301CD0* sprite;

    if (room < GBA_FIRST_ROOM && room != -1) {
        return 0;
    }
    flippedX = flipX != 0;
    spritePalette = palette;
    synced = 0;
    for (port = 0; port < GBA_PLAYER_COUNT; port++) {
        s32 linkedPlayer = ResolveLinkedPlayerIndex(port);
        if (((*((u8*)gGameContext + 0x82)) & (u8)(1 << port)) == 0) {
            continue;
        }
        if (targetPort != port && (targetPort >= 0 || GetPlayerRoom(linkedPlayer) != room)) {
            continue;
        }
        base = sGbaSprites[port];
        sprite = base;
        slot = 0;
        for (; slot < GBA_SPRITE_SLOT_COUNT; sprite++, slot++) {
            if (sprite->f24 == 1 && sprite->f4 == handle) {
                break;
            }
        }
        if (slot < GBA_SPRITE_SLOT_COUNT) {
            sprite->f8 = room;
            *(JGeometry::TVec3<f32>*)&sprite->f10 = *(const JGeometry::TVec3<f32>*)pos;
            synced = 1;
            sprite->f1c = frame;
            sprite->f21 = flippedX;
            sprite->f22 = flipY;
        } else {
            sprite = base;
            for (remaining = GBA_SPRITE_SLOT_COUNT; remaining != 0; remaining--) {
                if (sprite->f24 == 0) {
                    sprite->f0 = priority;
                    sprite->f4 = handle;
                    sprite->f8 = room;
                    sprite->fc = targetPort;
                    *(JGeometry::TVec3<f32>*)&sprite->f10 = *(const JGeometry::TVec3<f32>*)pos;
                    synced = 1;
                    sprite->f1c = frame;
                    sprite->f21 = flippedX;
                    sprite->f20 = spritePalette;
                    sprite->f23 = showInSpecialMode;
                    sprite->f22 = flipY;
                    sprite->f24 = 1;
                    break;
                }
                sprite++;
            }
        }
    }
    return synced;
}

#pragma opt_propagation on
// Update the handle's small sprite or claim a free slot on each GBA in the room.
extern "C" s32 Actor_SyncSmallSpriteToGba(s32 handle, s32 room, const void* __restrict pos, s32 frame, u8 flipX, u8 usePlayerPalette, u8 flipY, u8 player) {
    s32 remaining;
    int playerPalette;
    int synced;
    s32 port;
    bool flippedX;
    int slot;
    register Elem28_80301CD0* base;
    Elem28_80301CD0* sprite;

    if (room < 8) {
        return 0;
    }
    flippedX = flipX != 0;
    synced = 0;
    playerPalette = (player & 3) | GBA_SPRITE_PLAYER_PALETTE_BASE;
    for (port = 0; port < 4; port++) {
        s32 linkedPlayer = ResolveLinkedPlayerIndex(port);
        if (((*((u8*)gGameContext + 0x82)) & (u8)(1 << port)) == 0) {
            continue;
        }
        if (GetPlayerRoom(linkedPlayer) != room) {
            continue;
        }
        base = sGbaSmallSprites[port];
        sprite = base;
        slot = 0;
        for (; slot < GBA_SMALL_SPRITE_COUNT; sprite++, slot++) {
            if (sprite->f24 == 1 && sprite->f4 == handle) {
                break;
            }
        }
        if (slot < GBA_SMALL_SPRITE_COUNT) {
            sprite->f8 = room;
            *(JGeometry::TVec3<f32>*)&sprite->f10 = *(const JGeometry::TVec3<f32>*)pos;
            synced = 1;
            sprite->f1c = frame;
            sprite->f21 = flippedX;
            sprite->f22 = flipY;
        } else {
            sprite = base;
            for (remaining = GBA_SMALL_SPRITE_COUNT; remaining != 0; remaining--) {
                if (sprite->f24 != 1) {
                    sprite->f4 = handle;
                    sprite->f8 = room;
                    *(JGeometry::TVec3<f32>*)&sprite->f10 = *(const JGeometry::TVec3<f32>*)pos;
                    sprite->f1c = frame;
                    sprite->f24 = 1;
                    sprite->f0 = 1;
                    if (usePlayerPalette) {
                        if (player == 4) {
                            sprite->f20 = GBA_SPRITE_SHARED_PALETTE;
                        } else {
                            sprite->f20 = (s32)playerPalette;
                        }
                    } else {
                        sprite->f20 = GBA_SPRITE_DEFAULT_PALETTE;
                    }
                    sprite->f21 = flippedX;
                    sprite->f23 = 0;
                    sprite->f22 = flipY;
                    synced = 1;
                    break;
                }
                ++sprite;
            }
        }
    }
    return synced;
}
#pragma opt_propagation reset
// fn_80307AC8 - effect spawn dispatcher: ids below 0x45 go to the small
// effect table (Actor_SyncSmallSpriteToGba), others to the generic effect spawner.
extern "C" s32 Actor_SyncSmallSpriteToGba(s32 caller, s32 room, const void* pos, s32 id, u8 on, u8 a, u8 b, u8 kind);


extern "C" s32 fn_80307AC8(u32 caller, s32 room, void* pos, s32 id, s32 on, s32 b, s32 target) {
    if (b == 2) {
        b = 0;
        id += 0x200;
    }
    if (id < 0x45) {
        return Actor_SyncSmallSpriteToGba(caller, room, pos, id, on != 0, 0, b != 0, 4);
    }
    return Actor_SyncSpriteToGba(caller, room, pos, id + 0x400, on ? 1 : 0, 2, target, 0, b ? 1 : 0, 0);
}

extern "C" u16 GbaLink_ReadWord(s32);
extern "C" void GbaLink_WritePacketHeader(s32, s32);
#pragma opt_common_subs off
#pragma opt_strength_reduction on
#pragma opt_lifetimes on
// Reads the words a player's GBA is sending into its link buffer (until the GBA stops sending or
// the packet is full, zero-padding the rest), copies them byte-swapped into the player's packet
// payload and stores the payload's checksum in the packet's first byte.
extern "C" void GbaLink_ReceiveChunk(s32 ctx, s32 player, u8 first) {
    if (first) {
        u8* packet = gGbaLinkPackets + player * 0x68;
        ((Packet_80301CD0*)packet)->code = GBA_PACKET_DATA_FIRST;
    } else {
        u8* packet = gGbaLinkPackets + player * 0x68;
        ((Packet_80301CD0*)packet)->code = GBA_PACKET_DATA_NEXT;
    }
    GbaLink_WritePacketHeader(ctx, player);
    s32 i;
    s32 start;
    s32 maxHalfwords = (gGbaPacketWordCounts[gGbaPacketSizeIndex] - 2) * 2;
    start = gGbaLinkReadPos[player];
    u16* data = (u16*)(gGbaLinkData + player * 0x100);
    for (i = 0; i < maxHalfwords; ++i) {
        data[start + i] = GbaLink_ReadWord(player);
        if (GbaLink_GetState(player) != 3) {
            u8* packet = gGbaLinkPackets + player * 0x68;
            u8 code = GBA_PACKET_DATA_LAST;
            gGbaLinkDone[player] = 1;
            ++i;
            gGbaLinkTimer[player] = 0;
            ((Packet_80301CD0*)packet)->code = code;
            break;
        }
    }
    gGbaLinkReadPos[player] += i;
    for (; i < maxHalfwords; ++i) {
        ((u16*)(gGbaLinkData + player * 0x100))[start + i] = 0;
    }
    s32 payloadWords = gGbaPacketWordCounts[gGbaPacketSizeIndex] - 2;
    u8* packet = gGbaLinkPackets + player * 0x68;
    u16* halfwords = (u16*)(gGbaLinkData + player * 0x100);
    for (s32 n = 0; n < payloadWords; n++) {
        volatile u16* src = &halfwords[start + n * 2];
        u32 word = (src[1] << 16) | src[0];
        ((u32*)packet)[n + 2] = tu80301_swapWord(word);
    }
    u32 sum = 0;
    MsgEntry_80301CD0* msg = &((MsgEntry_80301CD0*)(lbl_804FBC18 + player * 0x2380))[lbl_80504A18[player]];
    if (msg->f118 == 0) {
        int b;
        u8* p;
        int end;
        p = packet + 8;
        end = gGbaPacketWordCounts[gGbaPacketSizeIndex] * 4;
        for (b = 8; b < end; ++b) sum += *p++;
    } else {
        int b;
        u8* p;
        int end;
        p = packet + 8;
        end = gGbaPacketWordCounts[gGbaPacketSizeIndex] * 4;
        for (b = 8; b < end; ++b) sum += *p++;
    }
    packet[0] = sum;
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

    if (*((u8*)lbl_8053AAF0 + BOOT_SCREEN_STATE) >= 4) {
        s32 gameState = *(s32*)((u8*)gGameContext + 0x4c);
        if ((tu80301_isState7(gameState) & 0xff) || gameState == 0xb || gameState == 0xc) {
            ((Hi_80301CD0*)(gGbaLinkPackets + playerIndex * 0x68 + 3))->y = 9;
        } else {
            ((Hi_80301CD0*)(gGbaLinkPackets + playerIndex * 0x68 + 3))->y = 13;
        }
    } else {
        ((Hi_80301CD0*)(gGbaLinkPackets + playerIndex * 0x68 + 3))->y = 13;
    }
    GbaLink_WritePacketHeader(context, playerIndex);
    packet = gGbaLinkPackets + playerIndex * 0x68;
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

    linkedPlayer = ResolveLinkedPlayerIndex(playerIndex);
    if (*((u8*)lbl_8053AAF0 + BOOT_SCREEN_STATE) >= 4) {
        messageInProgress = 0;
        if (GbaLink_GetState(playerIndex) >= 1 && GbaLink_GetState(playerIndex) <= 5) messageInProgress = 1;
        ((Ctl4_80301CD0*)secondControl)->x = messageInProgress != 0;
        if (lbl_8053ACD0 != 0 && (*((u8*)gGameContext + 0x82) & (u8)(1 << playerIndex))) {
            ((Ctl4_80301CD0*)fourthControl)->x = tu80301_roomVisible(linkedPlayer) != 0;
        } else {
            ((Ctl4_80301CD0*)fourthControl)->x = 0;
        }
    } else {
        ((Ctl4_80301CD0*)secondControl)->x = 0;
        ((Ctl4_80301CD0*)fourthControl)->x = 0;
    }

    tu80301_clearCtl(packet, gGbaPacketWordCounts[gGbaPacketSizeIndex] - 7);

    MsgEntry_80301CD0* entry = &((MsgEntry_80301CD0*)(lbl_804FBC18 + playerIndex * 0x2380))[lbl_80504A18[playerIndex]];
    u32 checksum = 0;
    if (entry->f118 == 0) {
        int byteIndex;
        u8* payload;
        int packetEnd;
        payload = packet + 8;
        packetEnd = gGbaPacketWordCounts[gGbaPacketSizeIndex] * 4;
        for (byteIndex = 8; byteIndex < packetEnd; byteIndex++) checksum += *payload++;
    } else {
        int byteIndex;
        u8* payload;
        int packetEnd;
        payload = packet + 8;
        packetEnd = gGbaPacketWordCounts[gGbaPacketSizeIndex] * 4;
        for (byteIndex = 8; byteIndex < packetEnd; byteIndex++) checksum += *payload++;
    }
    packet[0] = checksum;
}

#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
extern "C" void GbaLink_WritePacketHeader(s32 unused, s32 i)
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

    r25 = ResolveLinkedPlayerIndex(i);
    off = i * 0x68;
    (q3 = (Rec3_80301CD0*)((e = gGbaLinkPackets + off) + 3))->lo = gGbaPacketSizeIndex;
    q2 = (Rec2_80301CD0*)(e + 2);
    q2->c = r25;
    if (GetPlayerRoom(r25) < 8) {
        q2->b = 0;
    } else {
        q2->b = GetPlayerRoom(r25) - 7;
    }
    i4 = i * 4;
    q2->a = *(s32*)(lbl_80506D48 + i4);

    if (lbl_8053ACD0 != 0 && tu80301_isPlayerOn(i)) {
        if (*(s32*)((u8*)gGameContext + 0x4c) == 9 || ((u8*)gGameContext)[0x80] != 0 ||
            (lbl_8053ACD8[i] != 0 && (GbaLink_GetState(i) < 1 || GbaLink_GetState(i) > 5))) {
            q2->flag = 1;
        } else {
            q2->flag = 0;
        }
        q3->m = gPlayerFadePhase[i] > 1 ? gPlayerFadeType[i] : (u8)0;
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
    if (((u8*)lbl_8053AAF0)[BOOT_SCREEN_STATE] < 4 || (((u8*)gGameContext)[0x82] & (u8)(1 << i)) == 0) {
        goto end;
    }
    ((Rec4a_80301CD0*)p4)->lo = *(s32*)((u8*)lbl_80506D38 + i4);
    *(s32*)((u8*)lbl_80506D38 + i4) = 0;
    if (lbl_8053ACD0 == 0 && !fn_80379F84(lbl_8053AD68)) {
        goto chain2;
    }
    if ((*(s32*)(lbl_80506D48 + i4) & 1) == 0) {
        Rec6_80301CD0* p6;
        ((Rec5a_80301CD0*)(e + 5))->lo = *(s32*)((u8*)gGameSharedState + i4 + 0xd8);
        ((Rec4a_80301CD0*)p4)->hi = (u8)(*(s32*)((u8*)gGameSharedState + i4 + 0xc8) / 4 - 1);
        u8 lo6 = fn_8037EE8C(i);
        p6 = (Rec6_80301CD0*)(e + 6);
        p6->lo = lo6;
        u8* times = gGameSharedState;
        x = *(s32*)(times + i4 + 0xe8) + 5000;
        if (x > 14999) {
            x = 14999;
        } else if (x < 0) {
            x = 0;
        }
        gGbaLinkPackets[off + 7] = (x >> 6) & 0xff;
        p6->hi = x & 0x3f;
    } else if (*(s32*)(lbl_80506D48 + i4) == 1) {
        u8* g = (u8*)gGameContext;
        u8 g88 = g[0x88];
        BOOL t = *(s32*)(g + 0x4c) == 0xb ? TRUE : FALSE;
        u8* h = (u8*)gGameOver;
        u8 cc;
        if (h != NULL && (h[0x40] == 1 || (u8)(h[0x40] - 3) <= 1 || h[0x40] == 6)) {
            cc = 1;
        } else {
            cc = 0;
        }
        p4->two = g88 | ((cc << 1) | t);
        ((Nib_80301CD0*)(e + 5))->hi = *(s32*)((u8*)gGameSharedState + i4 + 0xf8);
    }

chain2:
    if (lbl_8053ACD0 != 0) {
        if (*(s32*)(lbl_80506D48 + i4) == 2) {
            r25 = GetPlayerRoom(r25);
            ((Rec5_80301CD0*)(e + 5))->flag = fn_802D7804(GetAreaManager(), r25, 1);
        } else if ((*(s32*)(lbl_80506D48 + i4) & 1) == 1) {
            if (GetPlayerRoom(r25) >= 8) {
                bool blocked;
                if (*(s32*)((u8*)gGameContext + 0x4c) == 0xb) {
                    blocked = true;
                } else {
                    blocked = ((u8*)gGameContext)[0x88] == 2;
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
                            r26 = (*(s32*)((u8*)GetAreaManager() + 0xc4) + 59) / 60;
                            if (*((u8*)GetAreaManager() + 0x131f0) == 0 || r26 > 5) {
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
                r26 = GetPlayerRoom(r25);
                if (fn_802D7804(GetAreaManager(), r26, 0xc)) {
                    r26 = GetPlayerRoom(r25);
                    ((Rec5_80301CD0*)(e + 5))->two = (u32)((u16*)((u8*)GetAreaManager() + 0x131b8))[r26] >> 2;
                } else {
                    ((Rec5_80301CD0*)(e + 5))->two = (u8)fn_802351D8(r25) != 0;
                }
                r25 = GetPlayerRoom(r25);
                p4->two = (u32)((u16*)((u8*)GetAreaManager() + 0x131b8))[r25] >> 12;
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
            sGbaSmallSprites[i][j].f24 = 0;
            sGbaSmallSprites[i][j].f25 = 0;
            sGbaSmallSprites[i][j].f0 = 0;
            sGbaSmallSprites[i][j].f4 = -1;
        }
        for (int j = 0; j < 40; j++) {
            sGbaSprites[i][j].f24 = 0;
            sGbaSprites[i][j].f25 = 0;
            sGbaSprites[i][j].f0 = 0;
            sGbaSprites[i][j].f4 = -1;
            sGbaSprites[i][j].fc = -1;
        }
    }
}

extern "C" void fn_80308E90() {
    fn_80308D0C();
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
    s32 player = self;
    *(void**)player = lbl_804AA8B8;
    for (i = 0; i < 4; i++) {
        int zero = 0;
        lbl_80504A18[i] = zero;
        lbl_80504A28[i] = 0;
        clearMessageEntries((MsgEntry_80301CD0*)(lbl_804FBC18 + i * 0x2380));
        for (u32 k = 0; k < 0x2000; k++) {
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
        gGbaStageFilesQueued[i] = 0;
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
        gPlayerFadeType[i] = 0;
        gPlayerFadePhase[i] = 0;
        gPlayerFadeLevel[i] = 0;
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
            ((u16*)(gGbaLinkData + i * 0x100))[k] = 0;
        }
        gGbaLinkReadPos[i] = 0;
        gGbaLinkLength[i] = 0;
        ((volatile u8*)gGbaLinkTimer)[i] = 0;
        ((volatile u8*)lbl_8053AD20)[i] = 0;
        ((volatile u8*)gGbaLinkDone)[i] = 0;
        ((volatile u8*)lbl_8053AD28)[i] = 0;
        lbl_8053AD04[i] = 0;
    }
    gGbaPacketSizeIndex = 0;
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