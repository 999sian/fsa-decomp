// tu_800FE8C0: .text 0x800FE8C0-0x800FEDD0
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "types.h"

// Sprite animation sequencer: op selects a (direction-indexed) base frame
// table and a duration sequence; 0xFF loops, 0xFE holds and sets flag 0x20.
struct AnimSeq {
    s32 op;       // 0x00
    s32 prevOp;   // 0x04
    s32 frame;    // 0x08
    s8 dir;       // 0x0C
    u8 idx;       // 0x0D
    s32 timer;    // 0x10
    u32 flags;    // 0x14
};

// The tables live in another unit's data (this unit has none in the original).
extern const u8 lbl_8053C0E0[2]; // seq 0: {0x0A, 0xFF}
extern const u8 lbl_8053C0E4[8]; // seq 2: {1, 1, 1, 2, 1, 1, 1, 0xFE}
extern const u8 lbl_8053C0EC[5]; // seq 3: {1, 4, 1, 2, 0xFE}
extern const u8 lbl_8053C0F4[5]; // seq 5: {4, 4, 4, 0x1E, 0xFE}
extern const u8 lbl_8053C0FC[5]; // seq 7: {0x0A, 6, 0x0A, 6, 0xFF}
extern const u8 lbl_8053C104[4]; // ofs 7: {0, 1, 2, 1}
extern const u8 lbl_8053C108[4]; // seq 8: {0x0C, 2, 0x3C, 0xFE}
extern const u8 lbl_8053C10C[2]; // seq 9: {0x19, 0xFE}
#define sSeq0 lbl_8053C0E0
#define sSeq2 lbl_8053C0E4
#define sSeq3 lbl_8053C0EC
#define sSeq5 lbl_8053C0F4
#define sSeq7 lbl_8053C0FC
#define sOfs7 lbl_8053C104
#define sSeq8 lbl_8053C108
#define sSeq9 lbl_8053C10C

struct AnimSeqTables {
    s32 frame0[4];    // 0x00 {0x3C, 0x3D, 0x3E, 0x3F}
    s32 frame1[4];    // 0x10 {0x00, 0x08, 0x10, 0x18}
    u8 seq1[12];      // 0x20 {3 x8, 0xFF}
    s32 frame2[4];    // 0x2C {0x20, 0x27, 0x2E, 0x35}
    s32 frame3[4];    // 0x3C {0x252, 0x256, 0x25A, 0x25E}
    s32 frame4[4];    // 0x4C {0xF1, 0xF9, 0x101, 0x109}
    u8 seq4[12];      // 0x5C {3, 6, 6, 3, 3, 3, 6, 0x50, 3, 0xFE}
    u8 ofs4[12];      // 0x68 {0, 1, 2, 3, 4, 5, 6, 7, 0, 0}
    s32 frame5[4];    // 0x74 {0xA7, 0xAB, 0xAF, 0xB3}
    u8 frame6[4][12]; // 0x84
    u8 seq6[16];      // 0xB4 {4, 1 x11, 0xFE}
    s32 frame9[4];    // 0xC4 {0x6F, 0x77, 0x7F, 0x87}
};
extern const AnimSeqTables lbl_80463AA0;
#define sFrame0 (lbl_80463AA0.frame0)
#define sFrame1 (lbl_80463AA0.frame1)
#define sSeq1 (lbl_80463AA0.seq1)
#define sFrame2 (lbl_80463AA0.frame2)
#define sFrame3 (lbl_80463AA0.frame3)
#define sFrame4 (lbl_80463AA0.frame4)
#define sSeq4 (lbl_80463AA0.seq4)
#define sOfs4 (lbl_80463AA0.ofs4)
#define sFrame5 (lbl_80463AA0.frame5)
#define sFrame6 (lbl_80463AA0.frame6)
#define sSeq6 (lbl_80463AA0.seq6)
#define sFrame9 (lbl_80463AA0.frame9)
#pragma opt_propagation off

inline void restartIfChanged(AnimSeq* a) {
    if (a->op != a->prevOp) {
        a->prevOp = a->op;
        a->timer = 0;
        a->idx = 0;
        a->flags &= ~0x20;
    }
}

inline const u8* selectFrame(AnimSeq* a) {
    const u8* seq = 0;
    switch (a->op) {
    case 0:
        a->frame = sFrame0[a->dir];
        seq = sSeq0 + a->idx;
        a->frame += a->idx;
        break;
    case 1:
        a->frame = sFrame1[a->dir];
        seq = sSeq1 + a->idx;
        a->frame += a->idx;
        break;
    case 2:
        a->frame = sFrame2[a->dir];
        seq = sSeq2 + a->idx;
        a->frame += a->idx;
        break;
    case 3:
        a->frame = sFrame3[a->dir];
        seq = sSeq3 + a->idx;
        a->frame += a->idx;
        break;
    case 4:
        a->frame = sFrame4[a->dir];
        seq = sSeq4 + a->idx;
        a->frame += sOfs4[a->idx];
        break;
    case 5:
        a->frame = sFrame5[a->dir];
        seq = sSeq5 + a->idx;
        a->frame += a->idx;
        break;
    case 6:
        a->frame = sFrame6[a->dir][a->idx] + 0x8F;
        seq = sSeq6 + a->idx;
        break;
    case 7:
        a->frame = 0x36A;
        seq = sSeq7 + a->idx;
        a->frame += sOfs7[a->idx];
        break;
    case 8:
        a->frame = 0xE6;
        seq = sSeq8 + a->idx;
        a->frame += a->idx;
        break;
    case 9:
        a->frame = sFrame9[a->dir];
        seq = sSeq9 + a->idx;
        a->frame += a->idx;
        break;
    }
    return seq;
}

inline void advance(AnimSeq* a, const u8* seq) {
    if (a->timer == seq[0]) {
        a->timer = 0;
        a->idx++;
        if (seq[1] == 0xFF) {
            a->idx = 0;
        } else if (seq[1] == 0xFE) {
            a->idx--;
            a->flags |= 0x20;
        }
    }
    a->timer++;
}

inline const u8* selectFrameT(AnimSeq* a, const AnimSeqTables* t) {
    const u8* seq = 0;
    switch (a->op) {
    case 0:
        a->frame = t->frame0[a->dir];
        seq = sSeq0 + a->idx;
        a->frame += a->idx;
        break;
    case 1:
        a->frame = t->frame1[a->dir];
        seq = t->seq1 + a->idx;
        a->frame += a->idx;
        break;
    case 2:
        a->frame = t->frame2[a->dir];
        seq = sSeq2 + a->idx;
        a->frame += a->idx;
        break;
    case 3:
        a->frame = t->frame3[a->dir];
        seq = sSeq3 + a->idx;
        a->frame += a->idx;
        break;
    case 4:
        a->frame = t->frame4[a->dir];
        seq = t->seq4 + a->idx;
        a->frame += t->ofs4[a->idx];
        break;
    case 5:
        a->frame = t->frame5[a->dir];
        seq = sSeq5 + a->idx;
        a->frame += a->idx;
        break;
    case 6:
        a->frame = t->frame6[a->dir][a->idx] + 0x8F;
        seq = t->seq6 + a->idx;
        break;
    case 7:
        a->frame = 0x36A;
        seq = sSeq7 + a->idx;
        a->frame += sOfs7[a->idx];
        break;
    case 8:
        a->frame = 0xE6;
        seq = sSeq8 + a->idx;
        a->frame += a->idx;
        break;
    case 9:
        a->frame = t->frame9[a->dir];
        seq = sSeq9 + a->idx;
        a->frame += a->idx;
        break;
    }
    return seq;
}

#pragma opt_propagation on
extern "C" void fn_800FE8C0(AnimSeq* a) {
    restartIfChanged(a);
    advance(a, selectFrame(a));
}
// ---- from Game/fn_800FEB78.cpp


// fn_800FEB78(this, opcode): a "SetOpcode" trigger for the same class as
// fn_800FE8C0 (the event-script player generalized from the
// rupee-container's fn_800FA6B0) - sets this->0x0=opcode, this->0x4=0xa
// (a sentinel guaranteed not to equal any real opcode, forcing
// fn_800FE8C0's state-change reset on its next call), and this->0xc=0,
// then calls fn_800FE8C0(this) once immediately.
extern "C" void fn_800FEB78(void* this_, s32 opcode) {
    *(s32*)((char*)this_ + 0x0) = opcode;
    *(s32*)((char*)this_ + 0x4) = 0xa;
    *(u8*)((char*)this_ + 0xc) = 0;
    fn_800FE8C0((AnimSeq*)this_);
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
