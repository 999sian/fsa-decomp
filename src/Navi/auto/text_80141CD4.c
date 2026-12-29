#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80141cd4-0x80141ea4 (1 functions). split_file divides it into the game's real files.

extern void* lbl_802FF3AC;
extern void* lbl_802FF3A8;
extern void* lbl_802FF3A4;
extern u8 lbl_802C6E80[];
extern "C" void fn_8014EAE4(u32 voiceId);
extern "C" void fn_801409B0(void* inst);
extern "C" void fn_80141CD4(u32 seqId) {
    struct SeqNote {
        SeqNote* next;
        SeqNote* prev;
        u32 voiceId;
        u8 padC[8];
    };
    struct SeqInst {
        SeqInst* next;
        SeqInst* prev;
        u8 state;
        u8 index;
        u8 padA[2];
        u32 publicId;
        u8 pad10[0xe54];
        SeqNote* noteList[2];
        SeqNote* noteUsed;
        u8 padE70[0x6c];
        u32 crossFadeTime;
        u8 padEE0[0x1868 - 0xEE0];
    };
    struct SeqData {
        u8 note[0x1400];
        SeqInst instance[8];
    };
    SeqData* data = (SeqData*)lbl_802C6E80;
    u32 i;
    SeqNote* n;
    SeqInst* inst;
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
        inst = &data->instance[idx];
        switch (inst->state) {
        case 1:
            if (inst->prev != 0) {
                inst->prev->next = inst->next;
            } else {
                lbl_802FF3AC = inst->next;
            }
            for (i = 0; i < 2; i++) {
                for (n = inst->noteList[i]; n != 0; n = n->next) {
                    fn_8014EAE4(n->voiceId);
                }
            }
            for (n = data->instance[idx].noteUsed; n != 0; n = n->next) {
                fn_8014EAE4(n->voiceId);
            }
            fn_801409B0(inst);
            break;
        case 2:
            if (inst->prev != 0) {
                inst->prev->next = inst->next;
            } else {
                lbl_802FF3A8 = inst->next;
            }
            break;
        }
        if (inst->next != 0) {
            inst->next->prev = inst->prev;
        }
        inst->state = 0;
        if (lbl_802FF3A4 != 0) {
            ((SeqInst*)lbl_802FF3A4)->prev = inst;
        }
        inst->next = (SeqInst*)lbl_802FF3A4;
        inst->prev = 0;
        lbl_802FF3A4 = inst;
        return;
    }
    idx &= 0x7fffffff;
    inst = &data->instance[idx];
    if (inst->state != 0) {
        inst->crossFadeTime = 0;
    }
}
