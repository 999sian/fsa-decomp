#include "types.h"
#include "JSystem/JGeometry/Vec.h"


extern "C" void __dt__5ActorFv(void* this_, s32 flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void Actor_DrawSprite(void* this_, const void* name, s32 a, s32 b, s32 c, f32 f, f32 g);
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern void* lbl_804A7E58[];
extern const char lbl_8046C640[];
extern const f32 lbl_805407A0;
extern const f32 lbl_805407A4;
extern const f32 lbl_805407B4;
extern const f32 lbl_805407B8;
extern const f32 lbl_805407A8;
extern const f32 lbl_805407AC;
extern const f32 lbl_805407B0;
extern "C" s32 FindPlayerInBox(f32* pos, s32 a, s32 b, f32 z = 0.0f);
extern "C" u8 Talk_TryFinish(void* p);
extern "C" void fn_80230224(s32 a, s32 b);
extern "C" u8 fn_8023ED8C(s32 idx = 0);
extern "C" u8 fn_8023EBB8(s32 a);
extern "C" void* GetPlayerPosition(s32 a);
extern "C" u8 fn_802308E0(s32 a);
extern "C" void* GetActorPool(void);
extern "C" void Actor_CreateByID(void* mgr, s32 id, s32 a, void* pos, s32 b, s32 c, s32 d);
extern "C" void Camera_AddFocusPoint(void* a, void* b);
extern void* gGraphicsMgr;

struct TBoxCopy {
    f32 ix, iy, fx, fy;
};
extern "C" void* fn_802A40B8(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A7E58;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void fn_802A4118(u8* this_) {
    Actor_DrawSprite(this_, lbl_8046C640, 0x31, 0, 1, lbl_805407A0, lbl_805407A0);
    Actor_SyncSpriteToGba(*(void**)(this_ + 0x198), *(s32*)(this_ + 0x4), this_ + 0xc, 0x31, 0, 2, -1, 0, 0, 0);
}

extern "C" void UpdateImupPickup(u8* pickup) {
    // Apply gravity, spawn IMUP on collection and keep the pickup in the TV camera's focus.
    JGeometry::TVec3f playerPos;
    TBoxCopy bounds;
    f32 focus[3];
    s32 state = *(s32*)(pickup + 0x230);
    f32 startY = *(f32*)(pickup + 0x10);
    f32 startX = *(f32*)(pickup + 0xc);

    s32& playerIndex = *(s32*)(pickup + 0x238);
    s32& delay = *(s32*)(pickup + 0x234);

    switch (state) {
    case 0:
        if (0.0f != *(f32*)(pickup + 0x14) || 0.0f != *(f32*)(pickup + 0x44)) {
            JGeometry::TVec3f* velocity = (JGeometry::TVec3f*)(pickup + 0x3c);
            *(JGeometry::TVec3f*)(pickup + 0xc) += *velocity;
            velocity->z -= 0.3f;
            if (*(f32*)(pickup + 0x14) <= 0.0f) {
                *(f32*)(pickup + 0x14) = 0.0f;
                velocity->z = 0.0f;
                velocity->y = 0.0f;
                velocity->x = 0.0f;
            }
        }

        bounds = *(TBoxCopy*)(pickup + 0x60);
        bounds.ix = bounds.ix + startX;
        bounds.iy = bounds.iy + startY;
        bounds.fx = bounds.fx + startX;
        bounds.fy = bounds.fy + startY;
        playerIndex = FindPlayerInBox((f32*)&bounds, *(s32*)(pickup + 4), 1, 0.0f);

        if (playerIndex >= 0 && !fn_8023ED8C(playerIndex) && !fn_8023EBB8(playerIndex) && *(f32*)(pickup + 0x14) <= 0.0f) {
            playerPos = *(JGeometry::TVec3f*)GetPlayerPosition(playerIndex);
            *(f32*)(pickup + 0xc) = 6.0f + playerPos.x;
            *(f32*)(pickup + 0x10) = playerPos.y - 24.0f;
            if (fn_802308E0(playerIndex) == 1) {
                void* actorPool = GetActorPool();
                Actor_CreateByID(actorPool, 'IMUP', *(s32*)(pickup + 4), pickup + 0xc, ((playerIndex << 24) + 0x800000 + (playerIndex << 26)) + 0x14, -1, -1);
                pickup[0x11c] = 0;
            }
        }
        break;
    case 1:
        if (delay == 0 && Talk_TryFinish((void*)playerIndex)) {
            fn_80230224(playerIndex, 0);
            fn_80230224(*(s32*)(pickup + 0x90) & 0xf, 0);
            pickup[0x11c] = 0;
        } else if (delay != 0) {
            delay -= 1;
        }
        break;
    }

    if (*(s32*)(pickup + 4) < 8) {
        f32 y = *(f32*)(pickup + 0x10) - *(f32*)(pickup + 0x14);
        focus[0] = *(f32*)(pickup + 0xc);
        focus[1] = y;
        focus[2] = 0.0f;
        Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), focus);
    }
}

extern "C" void fn_802A4404(u8* this_) {
    *(f32*)(this_ + 0x60) = lbl_805407B4;
    *(f32*)(this_ + 0x64) = lbl_805407B4;
    *(f32*)(this_ + 0x68) = lbl_805407B8;
    *(f32*)(this_ + 0x6c) = lbl_805407B8;
    *(f32*)(this_ + 0x44) = lbl_805407A4;
    *(s32*)(this_ + 0x230) = 0;
}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
