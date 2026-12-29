#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014b528-0x8014b75c (1 functions). split_file divides it into the game's real files.

extern "C" u32 fn_8014DDC0(u32 vid);
extern "C" void macMakeActive(void* voice);
extern u32 lbl_802D5364[];
extern u8 lbl_802D4A80[];
extern u8* lbl_802FF3E0;
extern void (*lbl_802FF3E4)(u32 vid, u32 msg);
extern "C" void fn_8014B528(u8* voice, u32* step) {
    u32 msg;
    s32 off;
    u32 macId;
    u8 i;
    u8* info;
    u32 w1 = step[1];
    u32 idx = (w1 >> 8) & 0x1f;
    if (idx < 0x10) {
        msg = ((u32*)(voice + 0xac))[idx];
    } else {
        msg = lbl_802D5364[idx - 0x10];
    }

    u32 w0 = step[0];
    if (((w0 >> 8) & 0xff) == 0) {
        macId = w0 >> 16;
        if (macId != 0xffff) {
            info = lbl_802D4A80;
            off = 0;
            for (i = 0; i < info[0x210]; i++) {
                u8* v = lbl_802FF3E0 + off;
                if (*(u32*)(v + 0x34) != 0 && macId == *(u16*)(v + 0x102)) {
                    u32 id = fn_8014DDC0(*(u32*)(*(u8**)(v + 0xf8) + 8));
                    if (id != 0xffffffff) {
                        u8* dst = lbl_802FF3E0 + (id & 0xff) * 0x404;
                        if (dst[0x3ec] < 4) {
                            dst[0x3ec]++;
                            *(u32*)(dst + dst[0x3ee] * 4 + 0x3f0) = msg;
                            dst[0x3ee] = (dst[0x3ee] + 1) & 3;
                            if (dst[0x68] != 0 && *(u32*)(dst + 0x58) != 0) {
                                *(u32*)(dst + 0x38) = *(u32*)(dst + 0x64);
                                *(u32*)(dst + 0x34) = *(u32*)(dst + 0x58);
                                *(u32*)(dst + 0x58) = 0;
                                macMakeActive(dst);
                            }
                        }
                    }
                }
                off += 0x404;
            }
        } else if (lbl_802FF3E4 != NULL) {
            lbl_802FF3E4(*(u32*)(*(u8**)(voice + 0xf8) + 8), msg);
        }
    } else {
        u32 vidIdx = w1 & 0x1f;
        u32 vid;
        if (vidIdx < 0x10) {
            vid = ((u32*)(voice + 0xac))[vidIdx];
        } else {
            vid = lbl_802D5364[vidIdx - 0x10];
        }
        u32 id = fn_8014DDC0(vid);
        if (id != 0xffffffff) {
            u8* dst = lbl_802FF3E0 + (id & 0xff) * 0x404;
            if (dst[0x3ec] < 4) {
                dst[0x3ec]++;
                ((u32*)(dst + 0x3f0))[dst[0x3ee]] = msg;
                dst[0x3ee] = (dst[0x3ee] + 1) & 3;
                if (dst[0x68] != 0 && *(u32*)(dst + 0x58) != 0) {
                    *(u32*)(dst + 0x38) = *(u32*)(dst + 0x64);
                    *(u32*)(dst + 0x34) = *(u32*)(dst + 0x58);
                    *(u32*)(dst + 0x58) = 0;
                    macMakeActive(dst);
                }
            }
        }
    }
}
