#include "types.h"
// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80141b20-0x80141cd4 (1 functions). split_file divides it into the game's real files.

extern void* lbl_802FF3AC;
extern void* lbl_802FF3A8;
extern u8 lbl_802C8280[];
extern "C" void fn_8014EAE4(u32 voiceId);
extern "C" void fn_801409B0(void* inst);
extern "C" void fn_80141B20(u32 seqId) {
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
        u8 padE70[0x6a];
        u8 crossFlags;
        u8 padEDB[0x1868 - 0xEDB];
    };
    SeqInst* p;
    u32 key = seqId & 0x7fffffff;
    u32 idx;
    u32 i;
    SeqNote* n;
    SeqInst* inst;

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
        inst = &((SeqInst*)lbl_802C8280)[idx];
        if (inst->state == 1) {
            if (inst->prev != 0) {
                inst->prev->next = inst->next;
            } else {
                lbl_802FF3AC = inst->next;
            }
            if (inst->next != 0) {
                inst->next->prev = inst->prev;
            }
            inst->next = (SeqInst*)lbl_802FF3A8;
            if (lbl_802FF3A8 != 0) {
                ((SeqInst*)lbl_802FF3A8)->prev = inst;
            }
            inst->prev = 0;
            lbl_802FF3A8 = inst;
            inst->state = 2;

            for (i = 0; i < 2; i++) {
                n = inst->noteList[i];
                while (n != 0) {
                    fn_8014EAE4(n->voiceId);
                    n = n->next;
                }
            }
            n = inst->noteUsed;
            while (n != 0) {
                fn_8014EAE4(n->voiceId);
                n = n->next;
            }
            fn_801409B0(inst);
        }
        return;
    }
    idx &= 0x7fffffff;
    if (((SeqInst*)lbl_802C8280)[idx].state != 0) {
        ((SeqInst*)lbl_802C8280)[idx].crossFlags |= 8;
    }
}
