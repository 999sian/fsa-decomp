// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x8014d95c-0x8014dcb0 (1 functions). split_file divides it into the game's real files.
#include "dolphin/types.h"

struct VoiceLink {
    VoiceLink* next;
    VoiceLink* prev;
    u32 unk8;
    u32 id;
};

struct VoiceSlot {
    u8 unk0[0xec];
    u32 next;
    u32 prev;
    u32 id;
    VoiceLink* link;
    VoiceLink* head;
    u8 unk100[0x304];
};

extern VoiceSlot* lbl_802FF3E0;
extern VoiceLink* lbl_802FF46C;
extern VoiceLink* lbl_802FF470;
extern "C" void fn_8014ECCC(VoiceSlot*);

static inline void releaseVoiceLink(VoiceLink*& link) {
    if (link->prev) link->prev->next = link->next;
    else lbl_802FF46C = link->next;
    if (link->next) link->next->prev = link->prev;
    link->next = lbl_802FF470;
    if (lbl_802FF470) lbl_802FF470->prev = link;
    link->prev = 0;
    lbl_802FF470 = link;
    link = 0;
}

#pragma use_lmw_stmw off
extern "C" void fn_8014D95C(VoiceSlot* slot) {
    if (slot->id != -1U) {
        fn_8014ECCC(slot);
        if (slot->prev != -1U) {
            lbl_802FF3E0[(u8)slot->prev].next = slot->next;
            if (slot->next != -1U) {
                lbl_802FF3E0[(u8)slot->next].prev = slot->prev;
            }
            releaseVoiceLink(slot->link);
        } else if (slot->next != -1U) {
            slot->link->id = slot->next;
            lbl_802FF3E0[(u8)slot->next].prev = -1;
            lbl_802FF3E0[(u8)slot->next].head = slot->head;
            if (slot->link != slot->head) {
                releaseVoiceLink(slot->link);
            }
            slot->link = 0;
            slot->head = 0;
        } else if (slot->link != slot->head) {
            releaseVoiceLink(slot->link);
            releaseVoiceLink(slot->head);
        } else {
            releaseVoiceLink(slot->link);
            slot->head = 0;
        }
    }
}
#pragma use_lmw_stmw reset
