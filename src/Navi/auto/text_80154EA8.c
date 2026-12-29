// Navi Trackers (framework.dol) code that had no source file yet.
#include "types.h"

struct Voice_80154EA8 {
    u8 pad[8];
    u8* source;
    u8 padC[4];
    u32 flags;
    u8 pad14[0x28];
    int handle;
    u8 pad40[4];
    u16 id;
    u8 priority;
    u8 limit;
    u16 delay;
    f32 level;
};

struct Node_80154EA8 {
    Node_80154EA8* next;
    f32 params[5];
    Voice_80154EA8* voice;
};

struct Group_80154EA8 {
    u32 flags;
    Node_80154EA8* head;
    Node_80154EA8* current;
    u16 count;
};

extern Group_80154EA8 lbl_802E4240[];
extern u8 lbl_802FF4E2, lbl_802FF4E3;
extern f32 lbl_803019C8, lbl_803019EC, lbl_80301A08, lbl_80301A04;
extern "C" int fn_8014614C(u16, int, int, u8, int);
extern "C" void fn_80154A44(Voice_80154EA8*, f32, f32, f32, f32, f32);
// .text 0x80154ea8-0x801550d0 (1 functions). split_file divides it into the game's real files.

extern "C" void fn_80154EA8()
{
    f32 full = lbl_803019EC;
    f32 silent = lbl_803019C8;
    f32 high = lbl_80301A08;
    f32 low = lbl_80301A04;
    for (int i = 0; i < lbl_802FF4E3; i++) {
        Group_80154EA8* group = &lbl_802E4240[i];
        for (Node_80154EA8* node = group->head; node; node = node->next) {
            if (group->current && !(lbl_802FF4E2 && (group->flags & 0x80000000) &&
                                    group->count < group->head->voice->limit)) {
                f32 diff = node->params[0] - group->current->params[0];
                if (diff <= low)
                    continue;
                if (diff <= high) {
                    if (++node->voice->delay < 20)
                        continue;
                } else {
                    node->voice->delay = 0;
                }
            }
            Voice_80154EA8* v = node->voice;
            if ((node->voice->source && node->voice->source[0x1c] == 0xff) ||
                (v->handle = fn_8014614C(v->id, 127, 64,
                v->source ? v->source[0x1c] : v->priority, (v->flags & 0x10) != 0)) == -1) {
                if (!(v->flags & 2)) {
                    v->flags |= 0x40000;
                    v->flags &= ~0x20000;
                }
                continue;
            }
            if (!(v->flags & 0x20)) {
                v->flags |= 0x100000;
                v->level = silent;
            } else {
                v->level = full;
            }
            fn_80154A44(v, node->params[0], node->params[1], node->params[2],
                        node->params[3], node->params[4]);
            v->flags &= ~0x20000;
            group->count++;
            if (group->current)
                group->current = group->current->next;
        }
    }
}
