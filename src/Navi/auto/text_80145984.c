#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80145984-0x80145b14 (1 functions). split_file divides it into the game's real files.

extern u8* lbl_802FF3E0;
extern "C" u32 fn_8015766C(u32);
extern "C" u16 fn_80156AF4(u8*);
extern "C" void macSetPedalState(u8*, int);
extern "C" void fn_80157AC4(u32, u8);
extern "C" void fn_80157B00(u32);
extern "C" u32 fn_8014F468(u8*);
extern "C" void fn_80145984(u32 id)
{
    u8* voice = lbl_802FF3E0 + id * 0x404;
    if (fn_8015766C(id) || *(u32*)(voice + 0x34)) {
        macSetPedalState(voice, fn_80156AF4(voice) > 0x1f80);
        u64& flags = *(u64*)(voice + 0x114);
        if (flags & 0x20) {
            flags &= ~0x20ULL;
            flags |= 0x10;
            fn_80157AC4(id, voice[0x11f]);
        }
        if ((flags & 0x10000000090ULL) == 0x90) {
            flags &= ~0x90ULL;
            fn_80157B00(id);
            if ((flags & 0x20000000000ULL) && fn_8014F468(voice + 0x1dc)) {
                flags &= ~0x20000000000ULL;
            }
        }
    }
    if (voice[0xa8]) {
        voice[0xa8] = 0;
        *(u32*)(voice + 0x214) = 0x1fff;
    }
}
