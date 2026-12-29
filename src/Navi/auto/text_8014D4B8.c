#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014d4b8-0x8014d7c8 (1 functions). split_file divides it into the game's real files.

extern "C" u8* fn_801497C0(u16);
extern "C" u16 fn_8014723C(u8,u8);
extern "C" int fn_8014E080(u8,int,s16,u8);
extern "C" void fn_8014D95C(u8*);
extern "C" void fn_8014D1D8(u8*,int);
extern "C" int fn_8015766C(int);
extern "C" void fn_80155E7C(u8,u8,int);
extern "C" void fn_80156238(u8,u8);
extern "C" void fn_8014DEF0(u8*,u8);
extern "C" int fn_8014DCC4(u8*,u8);
extern "C" void fn_80157854(int);
extern "C" void fn_8014E4C8(u8*);
extern u8* lbl_802FF3E0;
extern u8* lbl_802FF44C;
extern "C" int fn_8014D4B8(u16 id, u8 key, int type, s16 value, u8 flags, u8 a, u8 b, u8 channel,
                          u8 group, u8 c, u16 index, u16 d, u8 mode, u8 e, u8 f, u32 arg) {
    u8* data = fn_801497C0(id);
    if (!data) return -1;
    if (!(flags & 0x80)) {
        u16 mapped = fn_8014723C(group, channel);
        if (mapped != 0xffff) key = mapped;
    }
    int slot = fn_8014E080(key, type, value, flags & 0x80 ? 1 : 0);
    if (slot == -1) return -1;
    u8* p = lbl_802FF3E0 + slot * 0x404;
    fn_8014D95C(p);
    if (*(int*)(p + 0x4c) != 2) {
        if (*(int*)(p + 0x4c) == 0) {
            if (!*(u8**)(p + 0x40)) lbl_802FF44C = *(u8**)(p + 0x3c);
            else *(u8**)(*(u8**)(p + 0x40) + 0x3c) = *(u8**)(p + 0x3c);
            if (*(u8**)(p + 0x3c)) *(u8**)(*(u8**)(p + 0x3c) + 0x40) = *(u8**)(p + 0x40);
        }
        fn_8014D1D8(p, 1);
        *(int*)(p + 0x4c) = 2;
    }
    *(u64*)(p + 0x114) = (*(u64*)(p + 0x114) & 0x10ULL) | 2;
    if (fn_8015766C(slot)) *(u64*)(p + 0x114) |= 1;
    *(u64*)(p + 0x98) = 0;
    if (flags & 0x80) {
        p[0x11d] = 1;
        flags &= 0x7f;
        fn_80155E7C(slot, 0xff, 1);
        fn_80156238(slot, 0xff);
        p[0x20a] = slot;
        p[0x20b] = 0xff;
        p[0x20c] = 0;
    } else {
        p[0x11d] = 0;
        p[0x20a] = channel;
        p[0x20b] = group;
        p[0x20c] = c;
    }
    *(u16*)(p + 0x102) = id;
    *(s16*)(p + 0x100) = value;
    *(int*)(p + 0x110) = 0x75300000;
    *(u16*)(p + 0x10e) = 0x400;
    *(u8**)(p + 0x34) = data;
    *(u8**)(p + 0x38) = data + index * 8;
    p[0x12f] = flags;
    *(u16*)(p + 0x12c) = flags;
    p[0x12e] = 0;
    p[0x208] = a;
    p[0x209] = b;
    p[0x20d] = d;
    p[0x8c] = p[0x8d] = 0;
    *(int*)(p + 0xec) = *(int*)(p + 0xf0) = *(int*)(p + 0x108) = -1;
    p[0x20e] = e;
    p[0x20f] = f;
    p[0x210] = arg ? 0 : 1;
    p[0x3ec] = p[0x3ed] = p[0x3ee] = 0;
    *(int*)(p + 0xf4) = (id << 16) | (flags << 8) | slot;
    fn_8014DEF0(p, key);
    int result = fn_8014DCC4(p, mode);
    if (result != -1) {
        if (*(int*)(p + 0x4c) != 0) {
            fn_8014D1D8(p, 0);
            *(u8**)(p + 0x3c) = lbl_802FF44C;
            if (lbl_802FF44C) *(u8**)(lbl_802FF44C + 0x40) = p;
            *(u8**)(p + 0x40) = 0;
            lbl_802FF44C = p;
            *(int*)(p + 0x4c) = 0;
        }
        return result;
    }
    if (fn_8015766C(slot)) fn_80157854(slot);
    fn_8014E4C8(p);
    return -1;
}
