#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014def0-0x8014e080 (1 functions). split_file divides it into the game's real files.

extern u32 lbl_802E1C00[];
extern u16 lbl_802FF474;
extern "C" void fn_8014DE10(u8*);
extern "C" void fn_80157694(u8, u32);
extern "C" void fn_8014DEF0(u8* voice, u8 priority)
{
    u8* base = (u8*)lbl_802E1C00;
    u8 id = *(u32*)(voice + 0xf4);
    u8* entry = base + id * 4 + 0x8c0;
    if (*(u16*)(entry + 2) == 1) {
        if (voice[0x10c] == priority) return;
        fn_8014DE10(voice);
    }
    *(u16*)(entry + 2) = 1;
    entry[0] = 0xff;
    u8* head = base + priority + 0x9c0;
    if ((entry[1] = *head) != 0xff) {
        base[0x8c0 + *head * 4] = id;
    } else if (lbl_802FF474 != 0xffff) {
        if (priority >= lbl_802FF474) {
            u16 cur, prev = lbl_802FF474;
            for (cur = prev; cur != 0xffff; cur = *(u16*)(base + cur * 4 + 0xAC0)) {
                if (cur > priority) break;
                prev = cur;
            }
            *(u16*)(base + prev * 4 + 0xAC0) = priority;
            *(u16*)(base + priority * 4 + 0xAC2) = prev;
            *(u16*)(base + priority * 4 + 0xAC0) = cur;
            if (cur != 0xffff) *(u16*)(base + cur * 4 + 0xAC2) = priority;
        } else {
            *(u16*)(base + priority * 4 + 0xAC0) = lbl_802FF474;
            *(u16*)(base + priority * 4 + 0xAC2) = 0xffff;
            *(u16*)(base + lbl_802FF474 * 4 + 0xAC2) = priority;
            lbl_802FF474 = priority;
        }
    } else {
        *(u16*)(base + priority * 4 + 0xAC0) = 0xffff;
        *(u16*)(base + priority * 4 + 0xAC2) = 0xffff;
        lbl_802FF474 = priority;
    }
    *head = id;
    voice[0x10c] = priority;
    fn_80157694(*(u32*)(voice + 0xf4), (priority << 24) | (*(u32*)(voice + 0x110) >> 15));
}
