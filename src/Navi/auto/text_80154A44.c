// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80154a44-0x80154c64 (1 functions). split_file divides it into the game's real files.

#include "types.h"

struct SndPara {
    u8 ctrl;
    u8 pad;
    union {
        u8 val7;
        u16 val14;
    };
};

struct SndParaInfo {
    u8 numPara;
    u8 pad[3];
    SndPara* paraArray;
};

struct SndEmitter {
    u8 unk00[0x0c];
    SndParaInfo* paraInfo;
    u32 flags;
    u8 unk14[0x28];
    u32 vid;
    u8 unk40[0x0c];
    f32 fade;
};

extern "C" int fn_8014637C(u32 vid, u8 ctrl, s32 value);
extern "C" int fn_80146464(u32 vid, u8 ctrl, u32 value);
extern "C" void fn_80154A44(SndEmitter* em, f32 vol, f32 pan, f32 unused, f32 span, f32 doppler) {
    u32 vid = em->vid;
    f32 v;
    s32 c;
    u32 d;
    u8 i;
    SndPara* para;

    if (em->flags & 0x100000) {
        v = 127.0f * (em->fade * vol);
        c = (s32)v;
        if ((u8)v > 127) {
            c = 127;
        }
        fn_8014637C(vid, 7, c);
    } else {
        v = 127.0f * vol;
        c = (s32)v;
        if ((u8)v > 127) {
            c = 127;
        }
        fn_8014637C(vid, 7, c);
    }

    v = 64.0f * (1.0f + pan);
    c = (s32)v;
    if ((u8)v > 127) {
        c = 127;
    }
    fn_8014637C(vid, 10, c);

    v = 64.0f * (1.0f - span);
    c = (s32)v;
    if ((u8)v > 127) {
        c = 127;
    }
    fn_8014637C(vid, 0x83, c);

    v = 8192.0f * doppler;
    if ((u32)v > 0x3fff) {
        d = 0x3fff;
    } else {
        d = (u16)(u32)v;
    }
    fn_80146464(vid, 0x84, d);

    if (em->paraInfo != NULL) {
        para = em->paraInfo->paraArray;
        for (i = 0; i < em->paraInfo->numPara; para++, i++) {
            u8 ctrl = para->ctrl;
            if (ctrl < 0x40 || ctrl == 0x80 || ctrl == 0x84) {
                fn_80146464(vid, ctrl, para->val14);
            } else {
                fn_8014637C(vid, ctrl, para->val7);
            }
        }
    }
}
