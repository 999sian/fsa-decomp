// Game TU 801D7AFC-801D8400 (BGBL). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" bool IsGbaRoom(s32 id);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);

extern "C" void fn_801D7AFC(u8* this_) {
    if (((JGeometry::TVec3<f32>*)(this_ + 0x54))->isZero() == false && IsGbaRoom(*(s32*)(this_ + 4))) {
        Actor_SyncSpriteToGba(*(void**)(this_ + 0x198), *(s32*)(this_ + 4), this_ + 0xC,
                    *(s32*)(this_ + 0x280) + 0x1C7, 0, 2, -1, 1, 0, 0);
    }
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_804A4BB0[];
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void* fn_801D0F40(void* this_);

extern "C" u8* GetAreaManager(void);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, u32 a, s32 b, u32 c);
extern "C" u8 Actor_GetOverlappingPlayerMask(void* this_, s32 a);
extern "C" f32* GetPlayerPosition(s32 player);
extern "C" void HitPlayerGroup(s32 player, u32 a, f32* vec, s32 mode);
extern "C" void fn_801D1C18(void*);
extern "C" void UpdateEmitterPosition(void* h, JGeometry::TVec3<f32>* pos, u32 a, u32 b, u32 c);

#pragma opt_propagation reset
extern "C" void fn_801D7BA0(u8* this_) {
    s32 i;
    s32 mode;
    if (((JGeometry::TVec3<f32>*)(this_ + 0x3C))->isZero()) {
        Actor_HitOverlappingPlayers(this_, *(u32*)(this_ + 0x114), -1, 1);
        goto end;
    }
    s32 idx = *(s32*)(this_ + 0x4);
    u8* mgr = GetAreaManager();
    f32* r;
    if (idx < 8) {
        r = (f32*)(mgr + 0xcc);
    } else {
        r = (f32*)(mgr + 0xdc);
    }
    bool inside = ItemBase_inArea(r, (f32*)(this_ + 0xc));
    if (!inside) {
        this_[0x11c] = 0;
        goto end;
    }
    mode = 1;
    if (!IsGbaRoom(*(s32*)(this_ + 4))) {
        mode = 3;
    }
    u8 mask = Actor_GetOverlappingPlayerMask(this_, -1);
    if (mask) {
        for (i = 0; i < 4; i++) {
            if (mask & (1 << i)) {
                f32 v[2];
                f32 z = GetPlayerPosition(i)[2];
                f32 dy = GetPlayerPosition(i)[1] - z - *(f32*)(this_ + 0x40);
                v[0] = GetPlayerPosition(i)[0] - *(f32*)(this_ + 0x3C);
                v[1] = dy;
                HitPlayerGroup(i, *(u32*)(this_ + 0x114), v, mode);
            }
        }
    }
    if (mask) {
        this_[0x11c] = 0;
        goto end;
    }
    if (IsGbaRoom(*(s32*)(this_ + 4))) {
        fn_801D1C18(this_ + 0x270);
    }
    ((JGeometry::TVec3<f32>*)(this_ + 0xc))->add(*(JGeometry::TVec3<f32>*)(this_ + 0x3c));
end:
    UpdateEmitterPosition(*(void**)(this_ + 0x2a8), (JGeometry::TVec3<f32>*)(this_ + 0xc), 1, 2, 1);
    UpdateEmitterPosition(*(void**)(this_ + 0x2ac), (JGeometry::TVec3<f32>*)(this_ + 0xc), 1, 2, 1);
}
struct BGBL_Part {
    u8 pad0[0x98];
    f32 m98, m9C, mA0;
    u8 padA4[0xB0 - 0xA4];
    f32 mB0, mB4;
};

static inline void BGBL_syncPart(u8* this_, BGBL_Part* part) {
    if (part != 0) {
        part->m98 = *(f32*)(this_ + 0x54);
        part->m9C = *(f32*)(this_ + 0x58);
        part->mA0 = *(f32*)(this_ + 0x5C);
        f32 y = *(f32*)(this_ + 0x58);
        f32 x = *(f32*)(this_ + 0x54);
        part->mB0 = x;
        part->mB4 = y;
    }
}

static inline void BGBL_setScale(u8* this_, f32 s) {
    *(f32*)(this_ + 0x54) = s;
    *(f32*)(this_ + 0x58) = s;
    *(f32*)(this_ + 0x5C) = s;
    *(f32*)(this_ + 0x60) = -3.0f * s;
    *(f32*)(this_ + 0x64) = -3.0f * s;
    *(f32*)(this_ + 0x68) = 3.0f * s;
    *(f32*)(this_ + 0x6C) = 3.0f * s;
    *(f32*)(this_ + 0x70) = -6.0f * s;
    *(f32*)(this_ + 0x74) = -6.0f * s;
    *(f32*)(this_ + 0x78) = 6.0f * s;
    *(f32*)(this_ + 0x7C) = 6.0f * s;
    BGBL_syncPart(this_, *(BGBL_Part**)(this_ + 0x2A8));
    BGBL_syncPart(this_, *(BGBL_Part**)(this_ + 0x2AC));
}

extern "C" void BGBL_SetScale(u8* this_, f32 s) {
    BGBL_setScale(this_, s);
}

extern "C" void ItemBase_Init(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, void*, s32);
extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void* SpawnParticleEffect(s32 id, void* pos, s32 kind, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern char lbl_8053A140[8];

// Initializes a BGBL projectile: resets hit/attack boxes and ItemBase flags, then sets up
// either its looping GBA sprite animation (at full scale) or its two TV particle emitters (at scale 0).
extern "C" void BGBL_Init(u8* self) {
    enum {
        BGBL_FLAG_B0_DEFAULT = 4,
        BGBL_DEFAULT_DIRECTION = 2,
        BGBL_ATTACK_POWER = 2,
        BGBL_GBA_ANIM_LOOP = 2, // J3DFrameCtrl::EMode_LOOP
        BGBL_PARTICLE_CORE = 0x226,
        BGBL_PARTICLE_GLOW = 0x227,
    };
    struct Bgbl {
        /* 0x000 */ u8 unk_0x000[0x4];
        /* 0x004 */ s32 mRoom;
        /* 0x008 */ u8 unk_0x008[0x4];
        /* 0x00C */ JGeometry::TVec3<f32> mPos;
        /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
        /* 0x060 */ ItemHitBounds mHitBox;
        /* 0x070 */ ItemHitBounds mAttackBox;
        /* 0x080 */ ItemHitBounds mBox80;
        /* 0x090 */ u8 unk_0x090[0x98 - 0x90];
        /* 0x098 */ s32 mDirection;
        /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
        /* 0x0B0 */ s32 mFlagsB0;
        /* 0x0B4 */ u8 unk_0x0B4[0x114 - 0xB4];
        /* 0x114 */ s32 mAttackPower;
        /* 0x118 */ u8 unk_0x118[0x194 - 0x118];
        /* 0x194 */ u8 mField194;
        /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
        /* 0x230 */ u32 mItemFlags;
        /* 0x234 */ u8 unk_0x234[0x270 - 0x234];
        /* 0x270 */ u8 mAnimSeq[0x38]; // AnmSeqCtrl
        /* 0x2A8 */ void* mCoreEmitter;
        /* 0x2AC */ void* mGlowEmitter;
    };

    Bgbl* actor = (Bgbl*)self;
    ItemBase_Init(self);
    actor->mHitBox.minX = 1.0f;
    actor->mHitBox.minY = 1.0f;
    actor->mHitBox.maxX = -1.0f;
    actor->mHitBox.maxY = -1.0f;
    actor->mAttackBox.minX = actor->mHitBox.minX;
    actor->mAttackBox.minY = actor->mHitBox.minY;
    actor->mAttackBox.maxX = actor->mHitBox.maxX;
    actor->mAttackBox.maxY = actor->mHitBox.maxY;
    actor->mBox80.minX = 1.0f;
    actor->mBox80.minY = 1.0f;
    actor->mBox80.maxX = -1.0f;
    actor->mBox80.maxY = -1.0f;
    actor->mFlagsB0 = BGBL_FLAG_B0_DEFAULT;
    actor->mDirection = BGBL_DEFAULT_DIRECTION;
    actor->mItemFlags |= ITEMBASE_FLAG_NO_V24 | ITEMBASE_FLAG_FIXED_HEALTH;
    actor->mAttackPower = BGBL_ATTACK_POWER;
    actor->mField194 = 1;
    if (IsGbaRoom(actor->mRoom)) {
        AnmSeqCtrl_SetSequenceTable(actor->mAnimSeq, lbl_8053A140, 1);
        AnmSeqCtrl_SetSeq(actor->mAnimSeq, 0, BGBL_GBA_ANIM_LOOP, 0);
    } else {
        actor->mCoreEmitter = SpawnParticleEffect(actor->mRoom, &actor->mPos, BGBL_PARTICLE_CORE, 1, 2, 0, 0, 1, 1.0f);
        actor->mGlowEmitter = SpawnParticleEffect(actor->mRoom, &actor->mPos, BGBL_PARTICLE_GLOW, 1, 2, 0, 0, 1, 1.0f);
    }
    if (IsGbaRoom(actor->mRoom)) {
        BGBL_setScale(self, 1.0f);
    } else {
        BGBL_setScale(self, 0.0f);
    }
}

extern "C" void* fn_801D80F0(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A4BB0;
        ReleaseEmitter(*(void**)(p + 0x2a8));
        ReleaseEmitter(*(void**)(p + 0x2ac));
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_801D8194(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A4BB0;
    *(int*)((char*)this_ + 0x2a8) = 0;
    *(int*)((char*)this_ + 0x2ac) = 0;
    return this_;
}

// The compiler initializes the nine shared JAS pools and registers their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
