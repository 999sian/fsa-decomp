#include "dolphin/gx/GXStruct.h"
#include "JSystem/JGeometry/Vec.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Box.h"
extern "C" char lbl_804A8B78[];
extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__5ActorFv(void*, int);
extern "C" const float lbl_80540C10;
extern "C" const float lbl_80540C1C;
extern "C" const float lbl_80540C24;
extern "C" const float lbl_80540C28;

extern "C" float lbl_80540C14;
extern "C" float lbl_80540C18;
extern "C" char* lbl_8053AB10;
extern "C" void LightRenderer_DrawShadow(void*, int, float*, GXColor, float = 0.0f);
extern "C" void fn_802BE8F8(char* p) {
 if (*(s32*)(p+0x250)==0) {
  if (*(f32*)(p+0x254)>0.0f) {
   *(f32*)(p+0x254)-=6.0f;
   if (*(f32*)(p+0x254)<=0.0f) *(f32*)(p+0x254)=0.0f;
  } else *(f32*)(p+0x254)=0.0f;
 } else {
  if (*(f32*)(p+0x254)<200.0f) *(f32*)(p+0x254)+=6.0f;
  else *(f32*)(p+0x254)=200.0f;
 }
 f32 size=*(f32*)(p+0x254);
 GXColor color;
 JGeometry::TVec3<f32> pos(8.0f+*(f32*)(p+0xc),8.0f+*(f32*)(p+0x10),0.0f);
 color.r=0; color.g=0; color.b=0; color.a=0x80;
 int room=*(int*)(p+4);
 LightRenderer_DrawShadow(*(void**)(lbl_8053AB10+0x2c),room,&pos.x,color,size);
}

extern "C" float lbl_80540C20;
extern "C" void* SpawnParticleEffect(u32 owner, void* pos, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e, f32 scale);
extern "C" float lbl_80540C20;
extern "C" s32 fn_8023AB94(const f32* box, u32 owner, f32* pos);
extern "C" s32 fn_801F2718(void* this_, u32 code);
extern "C" u32 fn_80226998(void* p, s32 layer);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 flag);
#pragma opt_propagation off
// Torch update. Unlit (state 0): lights when hit (0x94), touched by fire ('FIRE') or by
// whatever fn_8023AB94 finds in its box, if it stands on tile 0x3d/0x1de: spawns flame
// emitters, plays the ignite sound. Lit (state 1): goes out when v11() fails or, for a timed
// torch (0x240 == 1), when its burn time runs out, leaving a smoke emitter for 40 frames.
extern "C" void Torch_Update(char* p) {
    JGeometry::TVec2<f32> center;
    JGeometry::TBox2<f32> hitBox;
    if (*(s32*)(p + 0x248) == 0) {
        char* smoke = *(char**)(p + 0x23c);
        if (smoke != 0) {
            *(u32*)(smoke + 0xf4) |= 1;
            *(s32*)(smoke + 0x24) = 1;
            *(void**)(p + 0x23c) = 0;
        }
    } else {
        *(s32*)(p + 0x248) -= 1;
    }
    hitBox.set(*(JGeometry::TBox2<f32>*)(p + 0x60));
    center.set(8.0f + *(float*)(p + 0xc), 8.0f + *(float*)(p + 0x10));
    hitBox.addPos(center);

    switch (*(s32*)(p + 0x230)) {
    case 0:
        if ((*(u16*)(p + 0x94) != 0 || fn_8023AB94(&hitBox.i.x, *(u32*)(p + 4), &center.x) >= 0 ||
             fn_801F2718(p, 'FIRE') >= 0) &&
            ((u16)fn_80226998(p + 0xc, *(u32*)(p + 4)) == 0x3d ||
             (u16)fn_80226998(p + 0xc, *(u32*)(p + 4)) == 0x1de)) {
            *(void**)(p + 0x234) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 0xbd, 0, 0, 0, 0, 1, 1.0f);
            *(void**)(p + 0x238) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 0x54a, 0, 0, 0, 0, 1, 1.0f);
            ((Actor*)p)->v10(0xff, 1);
            Actor_PlaySound(p, 0x30005, 0);
            *(s32*)(p + 0xb0) = 0xc;
            char* smoke = *(char**)(p + 0x23c);
            if (smoke != 0) {
                *(u32*)(smoke + 0xf4) |= 1;
                *(s32*)(smoke + 0x24) = 1;
                *(void**)(p + 0x23c) = 0;
            }
            *(s32*)(p + 0x230) = 1;
            *(s32*)(p + 0x24c) = *(s32*)(p + 0x244);
            *(s32*)(p + 0x250) = 1;
            *(u16*)(p + 0x94) = 0;
        }
        break;
    case 1:
        if (*(s32*)(p + 0x24c) != 0) {
            *(s32*)(p + 0x24c) -= 1;
        }
        u8 stillLit = ((Actor*)p)->v11();
        if (stillLit == 0 || (*(s32*)(p + 0x240) == 1 && *(s32*)(p + 0x24c) == 0)) {
            *(void**)(p + 0x23c) = SpawnParticleEffect(*(u32*)(p + 4), p + 0xc, 0x57, 1, 0, 0, 0, 1, 1.0f);
            *(s32*)(p + 0x248) = 0x28;
            char* flame = *(char**)(p + 0x234);
            if (flame != 0) {
                *(u32*)(flame + 0xf4) |= 1;
                *(s32*)(flame + 0x24) = 1;
                *(void**)(p + 0x234) = 0;
            }
            flame = *(char**)(p + 0x238);
            if (flame != 0) {
                *(u32*)(flame + 0xf4) |= 1;
                *(s32*)(flame + 0x24) = 1;
                *(void**)(p + 0x238) = 0;
            }
            ((Actor*)p)->v10(0xff, 0);
            *(s32*)(p + 0xb0) = 0xd;
            *(s32*)(p + 0x230) = 0;
            *(s32*)(p + 0x250) = 0;
        }
        break;
    }
}
#pragma opt_propagation reset
extern "C" void* fn_802BED00(void* this_, short freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A8B78;
        if (*(void**)(p + 0x234) != 0) {
            ReleaseEmitter(*(void**)(p + 0x234));
        }
        if (*(void**)(p + 0x238) != 0) {
            ReleaseEmitter(*(void**)(p + 0x238));
        }
        if (*(void**)(p + 0x23c) != 0) {
            ReleaseEmitter(*(void**)(p + 0x23c));
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            operator delete(this_);
        }
    }
    return this_;
}

#pragma opt_propagation off
extern "C" void fn_802BED94(char* p) {
    *(unsigned long*)(p + 0x240) = (*(unsigned long*)(p + 0x90) >> 22) & 0x1f;
    *(unsigned long*)(p + 0x244) = *(unsigned long*)(p + 0x90) & 0xfff;
    *(unsigned long*)(p + 0xb0) = 0xd;
    *(unsigned short*)(p + 0x94) = 0;
    *(unsigned long*)(p + 0x230) = 0;
    *(float*)(p + 0xc) = *(float*)(p + 0xc) + lbl_80540C1C;
    *(float*)(p + 0x10) = *(float*)(p + 0x10) + lbl_80540C1C;
    *(float*)(p + 0x60) = lbl_80540C24;
    *(float*)(p + 0x64) = lbl_80540C24;
    *(float*)(p + 0x68) = lbl_80540C28;
    *(float*)(p + 0x6c) = lbl_80540C28;
    *(unsigned long*)(p + 0x234) = 0;
    *(unsigned long*)(p + 0x238) = 0;
    *(unsigned long*)(p + 0x23c) = 0;
    *(unsigned long*)(p + 0x248) = 0;
    *(unsigned long*)(p + 0x24c) = 0;
    *(unsigned long*)(p + 0x250) = 0;
    *(float*)(p + 0x254) = lbl_80540C10;
}
#pragma opt_propagation reset
#include "JSystem/JAudio/JASFakeMatchFSA.h"
