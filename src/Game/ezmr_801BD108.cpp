// Game TU 801BD108-801BD8C0 (EZMR). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A3F90[];

extern "C" void* fn_801BD108(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A3F90;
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

extern "C" void* GetAreaManager(void);
extern "C" u8 isRoomSwitchSet(void* mgr, s32 id);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" void fn_801BD8C0(void* obj, const JGeometry::TVec3<f32>& pos, s32 angle);
extern const f32 lbl_8053EC70;

struct EzmrActor {
    u8 pad00[0x4];
    s32 mRoom; // 0x04
    u8 pad08[0x4];
    JGeometry::TVec3<f32> mPos; // 0x0c
    u8 pad18[0x2a8 - 0x18];
    s32 mNumBalls;    // 0x2a8
    s32 mBallIds[16]; // 0x2ac
    u8 mKeepBalls;    // 0x2ec
    s32 mSwitch;      // 0x2f0
    s32 mGap;         // 0x2f4
    s16 mSpeed;       // 0x2f8
    s16 mAngle;       // 0x2fa
    s16 mBallAngle;   // 0x2fc
};

static inline f32 ezmrScale(f32 value, f32 scale) {
    return value * scale;
}

static inline s16 ezmrGetSpeed(u8* this_) {
    s32 sw = *(s32*)(this_ + 0x2f0);
    s16 v = *(s16*)(this_ + 0x2f8);
    if (sw != 0 && isRoomSwitchSet(GetAreaManager(), sw)) {
        v = -v;
    }
    return v;
}

#pragma opt_propagation off
extern "C" void fn_801BD198(EzmrActor* this_) {
    s16 turn1;
    s16 turn2;
    s32 i;
    u8* p;
    s32 sw2;
    s32 sw1;
    EzmrActor* self;
    sw1 = this_->mSwitch;
    self = this_;
    turn1 = this_->mSpeed;
    if (sw1 != 0 && isRoomSwitchSet(GetAreaManager(), sw1)) {
        turn1 = -turn1;
    }
    self->mAngle += turn1;
    sw2 = self->mSwitch;
    turn2 = self->mSpeed;
    if (sw2 != 0 && isRoomSwitchSet(GetAreaManager(), sw2)) {
        turn2 = -turn2;
    }
    if (turn2 < 0) {
        self->mBallAngle = self->mAngle - 0x4000;
    } else {
        self->mBallAngle = self->mAngle + 0x4000;
    }
    f32 cosine = JMath::sincosTable_.mTable[(u16)self->mAngle >> 5].second;
    f32 stepX = JMath::sincosTable_.mTable[(u16)self->mAngle >> 5].first;
    stepX *= 16.0f;
    f32 stepY = ezmrScale(cosine, 16.0f);
    JGeometry::TVec3<f32> pos = self->mPos;
    pos.x += (f32)self->mGap * stepX;
    pos.y += (f32)self->mGap * stepY;
    p = (u8*)self;
    for (i = 0; i < self->mNumBalls; i++) {
        fn_801BD8C0(ActorPool_GetByHandle(GetActorPool(), *(s32*)(p + 0x2ac)), pos, self->mBallAngle);
        pos.x += stepX;
        pos.y += stepY;
        p += 4;
    }
}
#pragma opt_propagation reset
extern "C" void* fn_801BD640(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A3F90;
    *(s32*)((char*)this_ + 0x2a8) = 0;
    *(u8*)((char*)this_ + 0x2ec) = 0;
    *(s32*)((char*)this_ + 0x2f0) = 0;
    *(s32*)((char*)this_ + 0x2f4) = 0;
    *(s16*)((char*)this_ + 0x2f8) = 0;
    *(s16*)((char*)this_ + 0x2fa) = 0;
    *(s16*)((char*)this_ + 0x2fc) = 0;
    return this_;
}

extern "C" void ItemBase_Init(void* this_);
extern "C" void fn_801D0E58(void* this_);
extern "C" u16 DirectionToAngle(s32 dir);
extern "C" s32 Actor_CreateByID(void* mgr, u32 id, s32 owner, void* pos, u32 param, s32 a, s32 b);
extern const f32 lbl_8053EC80;
extern const f32 lbl_8053EC84;

#pragma opt_propagation off
// EZMR init: decodes the spawn parameter (ball count, start direction, speed, rotation sense, gap,
// switch, keep flag), sets the hit boxes and spawns the chain of 'FBOB' balls along the start angle.
extern "C" void Ezmr_Init(u8* this_) {
    EzmrActor* self = (EzmrActor*)this_;
    u32 clockwise;
    ItemBase_Init(this_);
    if (!((*(u32*)(this_ + 0x90) >> 17) & 1)) {
        fn_801D0E58(this_);
    }
    // spawn parameter: bit 31 = !keep balls, 26-30 switch, 24-25 speed, 20-23 gap - 1,
    // bit 16 clockwise, 8-15 start direction, 0-7 ball count
    self->mKeepBalls = (*(u32*)(this_ + 0x90) >> 31) ^ 1;
    self->mSwitch = (*(u32*)(this_ + 0x90) >> 26) & 0x1f;
    s32 speed = (*(u32*)(this_ + 0x90) >> 24) & 3;
    if (speed > 2) {
        speed = 2;
    } else if (speed < 0) {
        speed = 0;
    }
    self->mGap = ((*(u32*)(this_ + 0x90) >> 20) & 0xf) + 1;
    s32 dir = (*(u32*)(this_ + 0x90) >> 8) & 0xff;
    clockwise = (*(u32*)(this_ + 0x90) >> 16) & 1;
    if (dir > 3) {
        dir = 3;
    } else if (dir < 0) {
        dir = 0;
    }
    s32 numBalls = *(u32*)(this_ + 0x90) & 0xff;
    if (numBalls > 16) {
        numBalls = 16;
    } else if (numBalls < 1) {
        numBalls = 1;
    }
    self->mNumBalls = numBalls;
    self->mAngle = DirectionToAngle(dir);
    switch (speed) {
    case 0:
        self->mSpeed = 0x80;
        break;
    case 1:
        self->mSpeed = 0x100;
        break;
    default:
        self->mSpeed = 0x40;
        break;
    }
    if (clockwise == 0) {
        self->mSpeed = -self->mSpeed;
    }
    *(f32*)(this_ + 0x60) = 1.0f;
    *(f32*)(this_ + 0x64) = 1.0f;
    *(f32*)(this_ + 0x68) = -1.0f;
    *(f32*)(this_ + 0x6c) = -1.0f;
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7c) = *(f32*)(this_ + 0x6c);
    *(f32*)(this_ + 0x80) = 1.0f;
    *(f32*)(this_ + 0x84) = 1.0f;
    *(f32*)(this_ + 0x88) = -1.0f;
    *(f32*)(this_ + 0x8c) = -1.0f;
    *(u32*)(this_ + 0xb0) = 0;
    *(s32*)(this_ + 0x98) = 2;
    s16 turn;
    s32 i;
    int dropOnDeath;
    u8* ballSlot;
    s32 sw;
    sw = self->mSwitch;
    turn = self->mSpeed;
    // a set switch reverses the rotation
    if (sw != 0 && isRoomSwitchSet(GetAreaManager(), sw)) {
        turn = -turn;
    }
    if (turn < 0) {
        self->mBallAngle = self->mAngle - 0x4000;
    } else {
        self->mBallAngle = self->mAngle + 0x4000;
    }
    f32 cosine = JMath::sincosTable_.mTable[(u16)self->mAngle >> 5].second;
    f32 stepX = JMath::sincosTable_.mTable[(u16)self->mAngle >> 5].first;
    stepX *= 16.0f;
    f32 stepY = ezmrScale(cosine, 16.0f);
    JGeometry::TVec3<f32> pos = self->mPos;
    pos.x += (f32)self->mGap * stepX;
    pos.y += (f32)self->mGap * stepY;
    ballSlot = this_;
    for (i = 0; i < self->mNumBalls; i++) {
        dropOnDeath = self->mKeepBalls ? 0 : 1;
        *(s32*)(ballSlot + 0x2ac) = Actor_CreateByID(GetActorPool(), 'FBOB', self->mRoom, &pos, dropOnDeath, -1, -1);
        fn_801BD8C0(ActorPool_GetByHandle(GetActorPool(), *(s32*)(ballSlot + 0x2ac)), pos, self->mBallAngle);
        pos.x += stepX;
        pos.y += stepY;
        ballSlot += 4;
    }
}
#pragma opt_propagation reset

// The compiler generates startup code here to initialize nine shared JAudio pools and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
