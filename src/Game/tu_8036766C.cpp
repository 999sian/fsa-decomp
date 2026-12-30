#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "JSystem/JGeometry/Vec.h"
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JMath/JMath.h"


extern "C" char lbl_804ADFE8[];
extern "C" u8 sincosTable___5JMath[];
extern "C" u8* sManager__8JUTVideo;
extern "C" void UpdateEmitterPosition(void* obj, void* p, s32 a, s32 b, s32 c);
extern "C" void PlayerMgr_OfferInteraction(s32 a, s32 b, void* c, s32 d, s32 e);
extern "C" u8 Msg_StepMessageWindow(s32 a);
extern "C" void Talk_TryFinish(s32 a);
extern "C" u8 fn_8038BD08(s32 a, s32 b, s32 c, void* d, s32 e);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_8036766C(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804ADFE8;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

extern "C" void fn_803676CC(u8* param_1) {
    u8* p = *(u8**)(param_1 + 0x270);
    if (p != 0) {
        *(u32*)(p + 0xf4) |= 0x100;
        *(u8**)(param_1 + 0x270) = 0;
    }
    p = *(u8**)(param_1 + 0x274);
    if (p == 0) {
        return;
    }
    *(u32*)(p + 0xf4) |= 0x100;
    *(u8**)(param_1 + 0x274) = 0;
}

extern "C" u8 lbl_80474C20[];
extern "C" f32 lbl_80542C08;
extern "C" void Actor_DrawSprite(void* this_, void* name, s32 id, DrawRec* rec, s32 n, f32 a, f32 b);
extern "C" void fn_80367710(u8* param_1) {
    DrawRec rec;
    u8* p = param_1;
    if (*(s32*)(p + 0x268) != 0) {
        *(s32*)(p + 0x268) = *(s32*)(p + 0x268) - 1;
    }
    if (*(s32*)(p + 0x268) == 0) {
        *(s32*)(p + 0x268) = 1;
        *(s32*)(p + 0x26c) = *(s32*)(p + 0x26c) + 1;
        if (*(s32*)(p + 0x26c) >= 6) {
            *(s32*)(p + 0x26c) = 0;
        }
    }
    Actor_DrawSprite(p, lbl_80474C20, *(s32*)(p + 0x264) + *(s32*)(p + 0x26c), &rec, 7, lbl_80542C08, lbl_80542C08);
}

extern "C" const f32 lbl_80542C0C;
extern "C" const f32 lbl_80542C10;
extern "C" const f32 lbl_80542C14;
extern "C" const f32 lbl_80542C18;
extern "C" const f32 lbl_80542C1C;
extern "C" const f32 lbl_80542C20;
extern "C" const f32 lbl_80542C24;
extern "C" const f32 lbl_80542C28;
extern "C" const f32 lbl_80542C2C;
extern "C" const f32 lbl_80542C30;
extern "C" const f32 lbl_80542C34;
extern "C" const f32 lbl_80542C38;
extern "C" const f64 lbl_80542C40;
static inline void orbitScreenCenter(JGeometry::TVec3<f32>& out, int width, int height, const f32 zero = lbl_80542C24) {
 out.set((f32)width / 2.0f, (f32)height / 2.0f, zero);
}
static inline void orbitOffset(JGeometry::TVec3<f32>& out, s16 angle, const f32 radius) {
 f32 y;
 f32 x;
 f32 sine;
 f32 cosine;
 sine = JMath::sincosTable_.sinShort(angle);
 cosine = JMath::sincosTable_.cosShort(angle);
 x = cosine * radius;
 y = sine * radius;
 out.x = x;
 out.y = y;
 out.z = lbl_80542C24;
}


struct Tu80367888Owner : Actor {
 virtual void v19();
 virtual void v20();
 virtual void v21();
 virtual void setState(s32);
 s32 mState;
};

extern "C" void fn_80367888(u8* actor)
{
    // Move the actor and its emitters through the cutscene, then detach at the end of the orbit.
    JGeometry::TVec3<f32> messagePosition;
    JGeometry::TVec3<f32> orbitDisplacement;
    if (*(u8**)(actor + 0x270) != 0) {
        UpdateEmitterPosition(*(void**)(actor + 0x270), actor + 0xc, 0, -1, 1);
    }
    if (*(u8**)(actor + 0x274) != 0) {
        UpdateEmitterPosition(*(void**)(actor + 0x274), actor + 0xc, 0, -1, 1);
    }
    switch (*(s32*)(actor + 0x238)) {
    case 0:
        if (*(f32*)(actor + 0x10) > lbl_80542C0C + *(f32*)(actor + 0x25c)) {
            *(f32*)(actor + 0x10) -= lbl_80542C10;
            break;
        }
        *(f32*)(actor + 0x10) = lbl_80542C0C + *(f32*)(actor + 0x25c);
        {
    s16 zero = 0;
        *(f32*)(actor + 0x244) = *(f32*)(actor + 0xc);
        *(f32*)(actor + 0x248) = *(f32*)(actor + 0x10);
        *(f32*)(actor + 0x24c) = *(f32*)(actor + 0x14);
        (*(int*)(actor + 0x238))++;
        *(s16*)(actor + 0x240) = zero;
        break;
    }
    case 1:
        if (*(u8*)(actor + 0x230) == 0) {
            if (*(s16*)(actor + 0x240) >= 0) {
                *(f32*)(actor + 0x10) -= lbl_80542C14;
                if (*(f32*)(actor + 0x10) <= *(f32*)(actor + 0x248) - lbl_80542C18) {
                    *(s16*)(actor + 0x240) = -0x8000;
                }
            } else {
                *(f32*)(actor + 0x10) += lbl_80542C14;
                if (*(f32*)(actor + 0x10) >= lbl_80542C18 + *(f32*)(actor + 0x248)) {
                    *(s16*)(actor + 0x240) = 0;
                }
            }
        } else {
            if (*(f32*)(actor + 0x10) > *(f32*)(actor + 0x248)) {
                *(f32*)(actor + 0x10) -= lbl_80542C14;
            } else if (*(f32*)(actor + 0x10) < *(f32*)(actor + 0x248)) {
                *(f32*)(actor + 0x10) += lbl_80542C14;
            }
        }
        break;
    case 2: {
    s16 previousAngle = *(s16*)(actor + 0x240);
        s16 updatedAngle;
        *(s16*)(actor + 0x240) = previousAngle + 0x200;
        updatedAngle = *(s16*)(actor + 0x240);
        *(JGeometry::TVec3<f32>*)(actor + 0xc) = *(JGeometry::TVec3<f32>*)(actor + 0x244) + JGeometry::TVec3<f32>(lbl_80542C1C * JMath::sincosTable_.sinShort(*(s16*)(actor + 0x240)), lbl_80542C20 * JMath::sincosTable_.sinShort(*(s16*)(actor + 0x240) * 2), lbl_80542C24);
        PlayerMgr_OfferInteraction(0, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
        if (Msg_StepMessageWindow(0)) {
            Talk_TryFinish(0);
            *(s32*)(actor + 0x238) = *(s32*)(actor + 0x238) + 1;
        }
        break;
    }
    case 3: {
        s16 previousAngle = *(s16*)(actor + 0x240);
        s16 updatedAngle;
        if (previousAngle != 0 && (u16)previousAngle != 0x8000) {
            *(s16*)(actor + 0x240) = previousAngle + 0x200;
            f32 verticalOffset = lbl_80542C20 * JMath::sincosTable_.sinShort(*(s16*)(actor + 0x240) * 2);
 *(JGeometry::TVec3<f32>*)(actor + 0xc) = *(JGeometry::TVec3<f32>*)(actor + 0x244) + JGeometry::TVec3<f32>(lbl_80542C1C * JMath::sincosTable_.sinShort(*(s16*)(actor + 0x240)), verticalOffset, lbl_80542C24);
            break;
        }
        {
            u8* renderMode = *(u8**)((u8*)sManager__8JUTVideo + 4);
            orbitScreenCenter(messagePosition, *(u16*)(renderMode + 4), *(u16*)(renderMode + 6));
    messagePosition.y -= lbl_80542C2C;
            PlayerMgr_OfferInteraction(0, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
            s32 room = *(s32*)(actor + 4);
    ((u8 (*)(s32, s32, s32, JGeometry::TVec3<f32>, s32))fn_8038BD08)(0, 0x83a, room, messagePosition, 0x62);
            *(s32*)(actor + 0x238) = *(s32*)(actor + 0x238) + 1;
        }
        break;
    }
    case 4:
        PlayerMgr_OfferInteraction(0, *(s32*)(actor + 4), *(void**)(actor + 0x198), 1, 0);
        if (Msg_StepMessageWindow(0)) {
            Talk_TryFinish(0);
            (*(Tu80367888Owner**)(actor + 0x254))->setState(10);
            *(s32*)(actor + 0x238) = *(s32*)(actor + 0x238) + 1;
        }
        break;
    case 5:
    break;
    case 6: {
        f32 unkFloat1;
        s16 unkAngle;
        f32 unkFloat2;
        *(f32*)(actor + 0x23c) += lbl_80542C28;
        *(s16*)(actor + 0x240) = *(s16*)(actor + 0x240) + 0x800;
        if (*(f32*)(actor + 0x23c) < lbl_80542C30) {
            orbitDisplacement.x = *(f32*)(actor + 0x23c) * JMath::sincosTable_.cosShort(*(s16*)(actor + 0x240));
            orbitDisplacement.y = *(f32*)(actor + 0x23c) * JMath::sincosTable_.sinShort(*(s16*)(actor + 0x240));
            orbitDisplacement.z = lbl_80542C24;
        } else {
        *(f32*)(actor + 0x14) -= lbl_80542C34;
        f32 radius = *(f32*)(actor + 0x23c);
    f32 endRadius = lbl_80542C38;
    orbitOffset(orbitDisplacement, *(s16*)(actor + 0x240), __fabsf(endRadius - radius));
        if (radius >= endRadius) {
            u8* owner = *(u8**)(actor + 0x254);
            ((Tu80367888Owner*)owner)->setState(0xc);
            if (*(u8**)(actor + 0x270) != 0) {
                *(u32*)(*(u8**)(actor + 0x270) + 0xf4) |= 0x100;
                *(u8**)(actor + 0x270) = 0;
            }
            if (*(u8**)(actor + 0x274) != 0) {
                *(u32*)(*(u8**)(actor + 0x274) + 0xf4) |= 0x100;
                *(u8**)(actor + 0x274) = 0;
            }
            *(s32*)(owner + 0x230) = 0;
            detach__5ActorFv(actor);
        }
        }
        *(JGeometry::TVec3<f32>*)(actor + 0xc) = *(JGeometry::TVec3<f32>*)(actor + 0x244) + orbitDisplacement;
        break;
    }
    }
}

extern "C" void* GetActorPool(void);
extern "C" void* SpawnParticleEffect(u32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" f64 __psq_l(void* ptr, s32 offset, s32 w, s32 i);
extern "C" void __psq_st(f64 v, void* ptr, s32 offset, s32 w, s32 i);
extern "C" void fn_80367E24(u8* p) {
    s32 n = *(s32*)((u8*)GetActorPool() + 0x1008);
    s32 off;
    s32 i;
    for (i = 0, off = 0; i < n; off += 4, i++) {
        u8* actor = *(u8**)((u8*)GetActorPool() + off + 8);
        if (actor != 0 && *(u32*)(actor + 0x1a0) == 'DCR2') {
            *(s32*)(p + 0x250) = i;
            *(u8**)(p + 0x254) = actor;
            *(JGeometry::TVec3<f32>*)(p + 0x258) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
            break;
        }
    }
    *(s32*)(p + 0x238) = 0;
    *(f32*)(p + 0x23c) = 0.0f;
    *(s16*)(p + 0x240) = 0;
    *(s32*)(p + 0x264) = 0x1ee;
    *(void**)(p + 0x270) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x32c, 0, -1, 0, 0, 1);
    *(void**)(p + 0x274) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 1.0f, 0x184, 0, -1, 0, 0, 1);
    u8* e = *(u8**)(p + 0x270);
    if (e != 0) {
        e[0xbc] = 0x1e;
        e[0xbd] = 0xa0;
        e[0xbe] = 0xbe;
    }
    *(s32*)(p + 0x26c) = 0;
    *(s32*)(p + 0x268) = 1;
    p[0x230] = 0;
}

void __sinit_tu_8036766C_cpp(void) {}

