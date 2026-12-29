#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80142140-0x801422dc (1 functions). split_file divides it into the game's real files.

extern void* lbl_802FF3AC;
extern void* lbl_802FF3A8;
extern u8 lbl_802C6E80[];
extern "C" void fn_8014665C(u8 vol, u16 time, u8 vGroup, u8 ctrl, u32 seqId);
extern "C" void fn_80142140(u8 vol, u16 time, u32 seqId, u8 ctrl) {
    struct SeqInst {
        SeqInst* next;
        SeqInst* prev;
        u8 state;
        u8 index;
        u8 padA[2];
        u32 publicId;
        u8 pad10[0x314];
        u8 trackVGroup[64];
        u8 pad364[0xeb0 - 0x364];
        u8 defVGroup;
        u8 padEB1[0x1B];
        u8 crossVol2;
        u8 padECD[0xD];
        u8 crossFlags;
        u8 padEDB;
        u32 crossFadeTime;
        u8 padEE0[0x1868 - 0xEE0];
    };
    struct SeqData {
        u8 note[0x1400];
        SeqInst instance[8];
    };
    SeqData* data = (SeqData*)lbl_802C6E80;
    SeqInst* p;
    u32 key = seqId & 0x7fffffff;
    u32 idx;

    for (p = (SeqInst*)lbl_802FF3AC; p != 0; p = p->next) {
        if (p->publicId == key) {
            idx = (seqId & 0x80000000) | p->index;
            goto found;
        }
    }
    for (p = (SeqInst*)lbl_802FF3A8; p != 0; p = p->next) {
        if (p->publicId == key) {
            idx = (seqId & 0x80000000) | p->index;
            goto found;
        }
    }
    idx = 0xffffffff;
found:
    if (idx == 0xffffffff) {
        return;
    }
    if (!(idx & 0x80000000)) {
        fn_8014665C(vol, time, data->instance[idx].defVGroup, ctrl, seqId);
        SeqInst* inst = &data->instance[idx];
        for (u32 i = 0; i < 64; i++) {
            if (inst->trackVGroup[i] != inst->defVGroup) {
                fn_8014665C(vol, time, inst->trackVGroup[i], 0, 0xffffffff);
            }
        }
        return;
    }
    idx &= 0x7fffffff;
    switch (ctrl & 0xf) {
    case 0:
        data->instance[idx].crossVol2 = vol;
        break;
    case 1:
        data->instance[idx].crossFadeTime = 0;
        break;
    case 2:
        data->instance[idx].crossFlags |= 0x8;
        data->instance[idx].crossVol2 = vol;
        break;
    case 3:
        data->instance[idx].crossFlags |= 0x80;
        data->instance[idx].crossVol2 = vol;
        break;
    }
}
