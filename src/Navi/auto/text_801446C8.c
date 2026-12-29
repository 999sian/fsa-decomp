#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x801446c8-0x80144928 (1 functions). split_file divides it into the game's real files.

#pragma scheduling 603
extern "C" u8* fn_801499FC(u16);
extern "C" u16 fn_80155F70(u8, u8, u8);
extern "C" u32 fn_8014408C(u8, u8, u8, u32, u32*);
extern "C" u32 fn_80144308(u16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u16, u16, u8, u8, u8, u32);
extern "C" u32 fn_8014D4B8(u16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u16, u16, u8, u8, u8, u32);
#pragma scheduling 603
extern "C" u32 fn_801446C8(u16 id, s16 volume, u8 a, u8 b, u8 key, u8 velocity, u8 pan, u8 channel,
                          u8 set, u8 c, u16 d, u16 e, u32 flags, u8 f, u8 g, u32 h)
{
    u8* table = fn_801499FC(id);
    if (table && *(u16*)(table + (key & 127) * 8) != 0xffff) {
        u8* entry = table + (key & 127) * 8;
        int type = *(u16*)entry & 0xc000;
        if (type != 0x4000) {
            if (!(entry[3] & 128)) {
                int p = table[key * 8 + 3] - 64 + pan;
                if (p < 0) pan = 0;
                else if (p > 127) pan = 127;
                else pan = p;
            } else {
                pan = 128;
            }
            int note = (key & 127) + (s8)entry[2];
            if (note > 127) note = 127;
            else if (note < 0) note = 0;
            volume += *(s16*)(entry + 4);
            if (volume > 255) volume = 255;
            else if (volume < 0) volume = 0;
            if (!type) {
                u32 result, ok, status;
                if (fn_80155F70(65, channel, set) > 0x1f80) {
                    result = fn_8014408C(note & 127, channel, set, flags, &status);
                    ok = status == 0;
                } else {
                    result = -1;
                    ok = 1;
                }
                if (!ok) return -1;
                if (result != -1) return result;
                return fn_8014D4B8(*(u16*)entry, volume, a, b, note | (key & 128), velocity, pan, channel, set, c, d, e, flags, f, g, h);
            }
            return fn_80144308(*(u16*)entry, volume, a, b, note | (key & 128), velocity, pan, channel, set, c, d, e, flags, f, g, h);
        }
    }
    return -1;
}
