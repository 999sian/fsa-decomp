#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801584e8-0x80158708 (1 functions). split_file divides it into the game's real files.

extern "C" u32 fn_801CF6FC();
extern "C" u32 fn_801CF704();
extern "C" void* fn_80158DC4(u32);
extern "C" void fn_80158DEC(void*);
extern "C" void DCFlushRange(void*, u32);
extern "C" void fn_80158314(void*, u32, u32, u32, void*, void*);
extern "C" void fn_80158728();
extern volatile u8 lbl_802EB890[];
extern u32 lbl_802FF4F8;
extern u32 lbl_802FF4FC;
extern u32 lbl_802FF504;
extern "C" void fn_801584E8(u32 size)
{
    volatile u8* state = lbl_802EB890;
    u32 base;
    u16* buffer;
    base = fn_801CF6FC();
    buffer = (u16*)fn_80158DC4(0x500);
    u16* out = buffer;
    for (int i = 16; i > 0; --i) {
        for (int j = 0; j < 40; ++j)
            out[j] = 0;
        out += 40;
    }
    DCFlushRange(buffer, 0x500);
    volatile u8* done = &state[0x281];
    *done = 0;
    state[0x280] = 0;
    state[0x505] = 0;
    state[0x504] = 0;
    fn_80158314(buffer, base, 0x500, 0, 0, 0);
    while (!*done) {}
    fn_80158DEC(buffer);
    lbl_802FF4F8 = size + base;
    if (lbl_802FF4F8 > fn_801CF704())
        lbl_802FF4F8 = fn_801CF704();
    lbl_802FF4FC = base + 0x500;
    lbl_802FF504 = 0;
    fn_80158728();
}
