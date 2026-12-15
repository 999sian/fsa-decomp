// TU 0x80316e34-0x803172dc — Animated Effect Record Helpers (shared by JIJI, TWTG, FTGL).
#include "Game/esd/types.h"

#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#ifndef unknown
#define unknown jsys_unknown
#endif
#include "JSystem/JGeometry/Vec.h"
#include "Game/AnimEffectRec.h"

extern const s32 lbl_804715A8[4];
extern AnimFrame* lbl_804AADB8[4];
extern f32 lbl_805418B8;
extern "C" s32 fn_8037E9F4(s32 arg);
extern "C" void SpawnParticleEffect(s32 player, JGeometry::TVec3<f32>* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);

extern "C" s32 fn_80316E34(AnimEffectRec* r) {
    if (r->mode >= 0) {
        return r->frame;
    }
    return -1;
}

extern "C" void fn_80316E50(AnimEffectRec* r, s32 player, const JGeometry::TVec3<f32>& pos) {
    r->frame = -1;
    r->mode = -1;
    r->player = player;
    r->pos = pos;
}

extern "C" s32 fn_80316E74(AnimEffectRec* r, s32 arg) {
    s32 ret = -1;
    s32 mode = fn_8037E9F4(arg);
    if (mode != r->mode) {
        r->mode = mode;
        r->index = 0;
        r->timer = 0;
        if (mode >= 0) {
            ret = lbl_804715A8[mode];
        }
        if (mode == 3 && r->player < 8) {
            SpawnParticleEffect(r->player, &r->pos, lbl_805418B8, 0x275, 0, 0, 0, 0, 1);
            SpawnParticleEffect(r->player, &r->pos, lbl_805418B8, 0x276, 0, 0, 0, 0, 1);
        }
    }
    if (r->mode >= 0) {
        AnimFrame* tbl = lbl_804AADB8[r->mode];
        r->frame = tbl[r->index].frame;
        s16 dur = tbl[r->index].duration;
        if ((s16)dur != -1) {
            r->timer++;
            if (r->timer >= (s16)dur) {
                r->index++;
                s16 next = tbl[r->index].duration;
                if ((s16)next == -2) {
                    r->index = 0;
                } else if ((s16)next == -1 && r->player < 8) {
                    if (mode == 0) {
                        SpawnParticleEffect(r->player, &r->pos, lbl_805418B8, 0x275, 0, 0, 0, 0, 1);
                    } else if (mode == 1) {
                        SpawnParticleEffect(r->player, &r->pos, lbl_805418B8, 0x276, 0, 0, 0, 0, 1);
                    }
                }
                r->timer = 0;
            }
        }
    }
    return ret;
}

AnimEffectRec::~AnimEffectRec() {}

extern "C" {
void ResetResourceHandleRecord(AnimEffectRec* thisPtr) {
    thisPtr->frame = -1;
    thisPtr->mode = -1;
    thisPtr->index = 0;
    thisPtr->timer = 0;
}
}

#undef ALIGN_NEXT
#undef ALIGN_PREV
#undef ARRAY_SIZE
#undef ASM
#undef ATTRIBUTE_ALIGN
#undef IS_ALIGNED
#undef IS_NOT_ALIGNED
#undef MACROS_H
#undef MAX
#undef MIN
#undef NULL
#define NULL 0
#define unknown jsys_unknown
#include "JSystem/JAudio/JASFakeMatchFSA.h"
