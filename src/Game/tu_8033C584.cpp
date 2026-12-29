#define Vec SDKVec
#define PSMTXIdentity SDK_PSMTXIdentity
#include "JSystem/JGeometry/Vec.h"
#undef PSMTXIdentity
#undef Vec
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

extern "C" char lbl_804AC250[];
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" f32 lbl_80542178;
extern "C" f32 lbl_8054218C;
extern "C" f32 lbl_80542190;
extern "C" f32 lbl_80542194;
extern "C" f32 lbl_80542198;
extern "C" void* SpawnParticleEffect(u32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" char lbl_80471E10[];
extern "C" void Actor_DrawSprite(void* this_, void* p, s32 n, void* ids, s32 flag, f32 fa, f32 fb);
extern "C" void Actor_SyncSpriteToGba(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);
extern "C" void fn_8033C584(u8* this_) {
    DrawRec rec;
    if (*(s32*)(this_ + 0x238) < 0x3c) {
        u32 sign = *(u32*)(this_ + 0x234) >> 31;
        if (((*(u32*)(this_ + 0x234) & 1) ^ sign) - sign != 0) {
            return;
        }
    }
    rec.b2d = 1;
    Actor_DrawSprite(this_, lbl_80471E10, *(s32*)(this_ + 0x23c) + 0x5e, rec.ids, 1, lbl_80542178, lbl_80542178);
    Actor_SyncSpriteToGba(*(void**)(this_ + 0x198), *(void**)(this_ + 4), this_ + 0xc, *(s32*)(this_ + 0x23c) + 0x5e, 0, 2, -1, 0, 0, 0);
}

extern "C" f32 lbl_8054217C;
extern "C" f32 lbl_80542180;
extern "C" f32 lbl_80542184;
extern "C" f32 lbl_80542188;
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);
extern "C" f32* GetPlayerPosition(void* p);
extern "C" void detach__5ActorFv(void* p);
extern "C" void HomingSprite_Update(u8* actor) {
    // Recalculate the homing angle every five ticks and stop both emitters on expiry.
    f32 offsetX;
    f32 offsetY;
    ApproachClamped((f32*)(actor + 0x3c), *(f32*)(actor + 0x248), lbl_8054217C, lbl_80542180);
    ApproachClamped((f32*)(actor + 0x40), *(f32*)(actor + 0x24c), lbl_8054217C, lbl_80542180);
    ApproachClamped((f32*)(actor + 0x14), *(f32*)(actor + 0x250), lbl_80542184, lbl_80542180);
    ((JGeometry::TVec3<f32>*)(actor + 0xc))->add(*(JGeometry::TVec3<f32>*)(actor + 0x3c));
    if (*(u8**)(actor + 0x254) != 0) {
        u8* emitter = *(u8**)(actor + 0x254);
        *(f32*)(emitter + 0xa4) = *(f32*)(actor + 0xc);
        *(f32*)(emitter + 0xa8) = *(f32*)(actor + 0x10);
        *(f32*)(emitter + 0xac) = *(f32*)(actor + 0x14);
    }
    if (*(u8**)(actor + 0x258) != 0) {
        u8* emitter = *(u8**)(actor + 0x258);
        *(f32*)(emitter + 0xa4) = *(f32*)(actor + 0xc);
        *(f32*)(emitter + 0xa8) = *(f32*)(actor + 0x10);
        *(f32*)(emitter + 0xac) = *(f32*)(actor + 0x14);
    }
    switch (*(s32*)(actor + 0x230)) {
    case 0:
        if (*(s32*)(actor + 0x234) % 5 == 0) {
            offsetX = *(f32*)(actor + 0xc) - GetPlayerPosition(*(void**)(actor + 0x240))[0];
            offsetY = *(f32*)(actor + 0x10) - GetPlayerPosition(*(void**)(actor + 0x240))[1];
            f32 headingRadians = JMath::atanTable_.atan2_(-offsetX, -offsetY);
            *(s16*)(actor + 0x244) = (s16)(headingRadians * lbl_80542188);
        }
        f32 speed = lbl_8054218C;
        *(f32*)(actor + 0x248) = speed * JMath::sincosTable_.mTable[(u16)*(s16*)(actor + 0x244) >> 5].first;
        *(f32*)(actor + 0x24c) = speed * JMath::sincosTable_.mTable[(u16)*(s16*)(actor + 0x244) >> 5].second;
        break;
    }
    if (*(s32*)(actor + 0x234) % 4 == 0) {
        *(s32*)(actor + 0x23c) += 1;
        if (*(s32*)(actor + 0x23c) > 2) {
            *(s32*)(actor + 0x23c) = 0;
        }
    }
    *(s32*)(actor + 0x238) -= 1;
    if (*(s32*)(actor + 0x238) <= 0) {
        u8* emitter = *(u8**)(actor + 0x254);
        if (emitter != 0) {
            *(u32*)(emitter + 0xf4) |= 1;
            *(s32*)(emitter + 0x24) = 1;
        }
        emitter = *(u8**)(actor + 0x258);
        if (emitter != 0) {
            *(u32*)(emitter + 0xf4) |= 1;
            *(s32*)(emitter + 0x24) = 1;
        }
        detach__5ActorFv(actor);
    }
    *(s32*)(actor + 0x234) += 1;
}

extern "C" void fn_8033C968(u8* this_) {
    f32 zero = 0.0f;
    f32 f3 = 5.0f;
    f32 f2 = 10.0f;
    f32 f0 = -3.0f;
    *(u32*)(this_ + 0x240) = *(u32*)(this_ + 0x90) & 3;
    *(u32*)(this_ + 0x108) = 8;
    *(u32*)(this_ + 0x23c) = 0;
    *(f32*)(this_ + 0x248) = zero;
    *(f32*)(this_ + 0x24c) = zero;
    *(f32*)(this_ + 0x250) = zero;
    *(f32*)(this_ + 0x3c) = zero;
    *(f32*)(this_ + 0x40) = zero;
    *(f32*)(this_ + 0x44) = zero;
    *(f32*)(this_ + 0x3c) = f3;
    *(f32*)(this_ + 0x250) = f2;
    *(f32*)(this_ + 0x40) = f0;
    *(u32*)(this_ + 0x234) = 0;
    *(u32*)(this_ + 0x238) = 0xb4;
    *(u16*)(this_ + 0x244) = 0;
    *(u32*)(this_ + 0x230) = 0;
    *(void**)(this_ + 0x254) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x183, 0, 0, 0, 0, 1, 1.0f);
    *(void**)(this_ + 0x258) = SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x184, 0, 0, 0, 0, 1, 1.0f);
}

extern "C" Actor* fn_8033CA4C(Actor* param_1, s16 param_2)
{
    if (param_1 != 0) {
        *(void**)param_1 = lbl_804AC250;
        ReleaseEmitter(*(void**)((u8*)param_1 + 0x254));
        ReleaseEmitter(*(void**)((u8*)param_1 + 0x258));
        __dt__5ActorFv(param_1, 0);
        if (param_2 > 0) {
            operator delete(param_1);
        }
    }
    return param_1;
}


