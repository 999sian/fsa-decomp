#include "dolphin/types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014fc74-0x8014fe38 (1 functions). split_file divides it into the game's real files.

extern "C" void fn_8014FA84(u8*, u32);
extern "C" void fn_80157854(u32);
extern "C" u32 fn_80157A74(u32);
extern "C" u32 fn_80158020(u32);
extern "C" u32 fn_80158234(u32);
extern "C" u32 fn_8015825C(u32);
extern u8 lbl_802E2BC0[];
extern u8* lbl_802FF3E0;
#pragma scheduling 603
extern "C" void fn_8014FC74(void) {
    u8* base = lbl_802E2BC0;
    if (*(u32*)(base + 0x94c)) {
        u8* cursor = base;
        for (u32 i = 0; i < 64; i++, cursor++) {
            if (cursor[0x908] != 0xff && fn_80157A74(i)) {
                u8* p = base + (8 + cursor[0x908] * 0x24);
                u32 pos = fn_80158020(i);
                u32 aligned = p[2] == 5 ? pos / 14 * 14 : pos;
                switch (p[0]) {
                case 1:
                    fn_8014FA84(p, aligned);
                    break;
                case 2:
                    if (((*(u16*)(p + 0x12) << 8) | p[3]) == fn_80158234(p[3])) {
                        fn_8014FA84(p, aligned);
                        u32 last = *(u32*)(p + 12);
                        if (pos >= last)
                            *(s32*)(p + 8) -= pos - last;
                        else
                            *(s32*)(p + 8) -= *(u32*)(base + 4) - (last - pos);
                        *(u32*)(p + 12) = pos;
                        if ((*(u16*)(lbl_802FF3E0 + (p[3] * 0x404 + 0x206)) * 160 + 4095) / 4096 > *(s32*)(p + 8)) {
                            if (!fn_8015825C(p[3]))
                                fn_80157854(p[3]);
                            p[0] = 0;
                            base[0x908 + p[3]] = 0xff;
                        }
                    } else {
                        p[0] = 0;
                        base[0x908 + p[3]] = 0xff;
                    }
                    break;
                }
            }
        }
    }
}
#pragma scheduling reset
