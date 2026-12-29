// Navi Trackers (framework.dol) code that had no source file yet.
// .text 0x80142810-0x80142b40 (3 functions). split_file divides it into the game's real files.

#include "types.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u32 key;
} Node;

typedef struct NodeList {
    u8 unk_0x0[0x1c];
    Node *head;
} NodeList;

typedef struct SeqArrEntry {
    u32 time;
    u32 unk4;
    u16 id;
    u16 loopIdx;
} SeqArrEntry;

typedef struct SeqArrTrack {
    SeqArrEntry *base;
    SeqArrEntry *cur;
} SeqArrTrack;

typedef struct SeqTrack {
    u32 time;
    u32 baseTime;
    u8 *ptr;
    u8 unk0C[0x0c];
    u32 unk18;
    u8 unk1C[0x08];
    u32 unk24;
    u8 unk28[0x04];
} SeqTrack;

typedef struct SeqEvent {
    void *next;
    void *prev;
    u32 time;
    void *data;
    SeqTrack *track;
    u8 type;
    u8 trackId;
    u8 pad[2];
} SeqEvent;

typedef struct SeqGroup {
    u8 unk00[0x36];
    u8 noLoop;
    u8 unk37;
} SeqGroup;

typedef struct SeqInstance {
    u8 unk000[0x124];
    SeqArrTrack arrTrack[64];
    u8 unk324[0x40];
    SeqTrack track[64];
    u8 unkE64[0x80];
    SeqEvent event[64];
    u8 *trackToGroup;
    SeqGroup group[1];
} SeqInstance;

u8 *fn_80142810(u8 *param_1, u16 *param_2, s16 *param_3)
{
    u8 b0 = param_1[0];
    u8 b1 = param_1[1];

    if (b0 == 0x80 && b1 == 0) {
        return 0;
    }
    if (b0 & 0x80) {
        *param_2 = ((b0 & 0x7f) << 8) | b1;
        param_1 += 2;
    } else {
        *param_2 = b0;
        param_1 += 1;
    }
    b0 = param_1[0];
    b1 = param_1[1];
    if (b0 & 0x80) {
        *param_3 = (s16)(((s16)(((b0 & 0x7f) << 8) | b1)) << 1) >> 1;
        return param_1 + 2;
    }
    *param_3 = ((s16)b0 << 9) >> 9;
    return param_1 + 1;
}

extern SeqInstance *lbl_802FF390;
#pragma scheduling 603
extern "C" SeqEvent *fn_801428B4(u8 track) {
    u32 t;
    u8 *p;
    u32 b2;
    SeqArrTrack *arr = &lbl_802FF390->arrTrack[track];
    SeqTrack *trk = &lbl_802FF390->track[track];

    if (arr->cur != NULL) {
        SeqEvent *ev = &lbl_802FF390->event[track];
        ev->trackId = track;
        ev->track = trk;

        if (trk->ptr == NULL) {
        read_pattern:
            if (arr->cur->id == 0xffff) {
                arr->cur = NULL;
                return NULL;
            }
            if (arr->cur->id == 0xfffe) {
                if (lbl_802FF390->trackToGroup == NULL) {
                    if (lbl_802FF390->group[0].noLoop != 0) {
                        arr->cur = NULL;
                        return NULL;
                    }
                } else {
                    if (lbl_802FF390->group[lbl_802FF390->trackToGroup[track]].noLoop != 0) {
                        arr->cur = NULL;
                        return NULL;
                    }
                }
                ev->type = 3;
                ev->time = arr->cur->time;
                arr->cur = arr->base + arr->cur->loopIdx;
                return ev;
            }
            ev->type = 4;
            ev->time = arr->cur->time;
            ev->data = arr->cur;
            arr->cur++;
            return ev;
        }

        u32 t1 = trk->unk18;
        u32 t2 = trk->unk24;
        while (1) {
            t = *(u16 *)trk->ptr + trk->time;
            if (t < t1) {
                if (t >= t2) {
                    goto type1;
                }
                if (trk->ptr[2] == 0xff && trk->ptr[3] == 0xff) {
                    trk->ptr = NULL;
                    goto read_pattern;
                }
                ev->data = trk->ptr;
                trk->time = t;
                p = trk->ptr;
                b2 = p[2];
                if (b2 & 0x80) {
                    trk->ptr = p + 4;
                } else {
                    if ((b2 | p[3]) == 0) {
                        trk->ptr = p + 4;
                        continue;
                    }
                    trk->ptr = p + 6;
                }
                ev->type = 0;
                ev->time = t + trk->baseTime;
            } else if (t1 < t2) {
                ev->time = t1 + trk->baseTime;
                ev->type = 2;
            } else {
            type1:
                ev->time = t2 + trk->baseTime;
                ev->type = 1;
            }
            return ev;
        }
    }
    return NULL;
}
#pragma scheduling reset
extern "C" u8 *fn_80142810(u8 *param_1, u16 *param_2, s16 *param_3);
extern "C" void fn_80142ACC(NodeList *param_1, Node *param_2);
void fn_80142ACC(NodeList *param_1, Node *param_2)
{
    Node *cur = param_1->head;
    Node *prev = 0;

    while (cur != 0) {
        if (cur->key > param_2->key) {
            param_2->next = cur;
            param_2->prev = prev;
            if (prev != 0) {
                prev->next = param_2;
            } else {
                param_1->head = param_2;
            }
            cur->prev = param_2;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    param_2->prev = prev;
    if (prev != 0) {
        prev->next = param_2;
    } else {
        param_1->head = param_2;
    }
    param_2->next = 0;
}
