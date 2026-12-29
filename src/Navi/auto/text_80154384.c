// Navi Trackers (framework.dol) code that had no source file yet.

#include "Navi/musyx_studio.h"

extern "C" int synthAddStudioInput(u8, SND_STUDIO_INPUT*);
extern "C" int synthRemoveStudioInput(u8, SND_STUDIO_INPUT*);

struct AudioRoom {
    u8 unk[0x1c];
    u8 studio;
};

struct AudioDoor {
    AudioDoor* next;
    u8 unk04[0x10];
    f32 gain;
    u8 unk18[4];
    u8 aux;
    u8 studio;
    AudioRoom* a;
    AudioRoom* b;
    u32 flags;
    u8 unk2c[8];
    SND_STUDIO_INPUT input;
};

extern AudioDoor* lbl_802FF4D8;
// .text 0x80154384-0x80154560 (1 functions). split_file divides it into the game's real files.

#pragma scheduling 603
#pragma opt_strength_reduction on
extern "C" void fn_80154384(void)
{
    for (AudioDoor* d = lbl_802FF4D8; d; d = d->next) {
        if (!(d->flags & 0x80000000)) {
            if (d->a->studio == 0xff || d->b->studio == 0xff)
                continue;
            f32 gain = d->gain;
            d->input.volA = d->aux * gain;
            d->input.volB = 0;
            d->input.vol = 127.0f * gain;
            if (d->flags & 1) {
                d->input.srcStudio = d->b->studio;
                synthAddStudioInput(d->a->studio, &d->input);
            } else {
                d->input.srcStudio = d->a->studio;
                synthAddStudioInput(d->b->studio, &d->input);
            }
            d->flags |= 0x80000000;
        } else if (d->a->studio == 0xff || d->b->studio == 0xff) {
            if ((d->a->studio != 0xff && d->a->studio == d->studio) ||
                (d->b->studio != 0xff && d->b->studio == d->studio)) {
                synthRemoveStudioInput(d->studio, &d->input);
            }
            d->flags &= 0x7fffffff;
        } else {
            f32 gain = d->gain;
            d->input.volA = d->aux * gain;
            d->input.volB = 0;
            d->input.vol = 127.0f * gain;
        }
    }
}
#pragma opt_strength_reduction reset
#pragma scheduling reset
