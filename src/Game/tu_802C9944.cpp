#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry.h"


extern "C" void* lbl_804A8EF8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_802C9944(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804A8EF8;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

// Resource holder at gGameContext+0xa4; slot 4 looks a resource up by type and name
struct ObjSlots {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* v4(u32 type, const char* name);
};

extern "C" void* gGameContext;
extern "C" void* gGraphicsMgr;
extern "C" const char sFadingCoverTextureName[] = "black.bti";
extern "C" void Sprite_DrawTexture(void* a, void* b, u32 c, u8* d);
extern "C" void* ResolveLinkedPlayerIndex(s32 i);
extern "C" void* GetPlayerPosition(void* p);
extern "C" void SpawnParticleEffect(void* obj, void* pos, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" void Actor_PlaySound(void* obj, s32 a, s32 b);
// Draw the black cover at its current opacity in TV rooms.
extern "C" void FadingCover_Draw(FadingCoverActor* cover) {
    DrawRec draw;
    Mtx scale;

    scale[0][3] = 0.0f;
    scale[1][3] = 0.0f;
    scale[2][3] = 0.0f;
    if (cover->useLowerLayer == 0) {
        draw.mLayer = 1;
        draw.mSubLayer = 1;
    } else {
        draw.mLayer = -1;
        draw.mSubLayer = 0;
    }
    f32 scaleX = cover->widthTiles;
    f32 scaleZ = cover->heightTiles;
    scale[0][0] = scaleX;
    scale[0][1] = 0.0f;
    scale[0][2] = 0.0f;
    scale[1][0] = 0.0f;
    scale[1][1] = 1.0f;
    scale[1][2] = 0.0f;
    scale[2][0] = 0.0f;
    scale[2][1] = 0.0f;
    scale[2][2] = scaleZ;
    s32 alpha = cover->alpha;
    ((u8*)&draw.w10)[0] = 0xff;
    ((u8*)&draw.w10)[1] = 0xff;
    ((u8*)&draw.w10)[2] = 0xff;
    ((u8*)&draw.w10)[3] = alpha;
    ((u8*)&draw.w14)[0] = 0;
    ((u8*)&draw.w14)[1] = 0;
    ((u8*)&draw.w14)[2] = 0;
    ((u8*)&draw.w14)[3] = alpha;
    draw.mMatrix = scale;
    void* texture = (*(ObjSlots**)((u8*)gGameContext + GAME_UI_ARCHIVE))->v4('TIMG', sFadingCoverTextureName);
    if ((s32)cover->mRoom < 8) {
        Sprite_DrawTexture(*(void**)((u8*)gGraphicsMgr + 0x20), &cover->mPos, (u32)texture, (u8*)&draw);
    }
}

struct PointF {
    f32 x;
    f32 y;
    f32 z;
};

// Fading cover: checks whether any player stands inside the actor's box
// (box +0x60..+0x6c offset by the actor's position) and steps a small state
// machine that fades the alpha at +0x244 out while covered (0: idle, 1: just
// entered, 2: faded out, 3: fading back in).
extern "C" void fn_802C9BCC(u8* this_) {
    u8 playerInside = 0;
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    f32 posX;
    f32 posY = *(f32*)(this_ + 0x10);
    top = *(f32*)(this_ + 0x64);
    bottom = *(f32*)(this_ + 0x6c);
    top += posY;
    bottom += posY;
    posX = *(f32*)(this_ + 0xc);
    left = *(f32*)(this_ + 0x60);
    right = *(f32*)(this_ + 0x68);
    left += posX;
    right += posX;
    s32 player;

    // Multiplayer: test each of the four players.
    if (((u8*)gGameContext)[0x7e] == 1) {
        for (player = 0; player < 4; player++) {
            u8 isActive = (((u8*)gGameContext)[0x82] & (u8)(1 << player)) != 0;
            if (isActive == 1) {
                JGeometry::TVec3f pos(*(Vec*)GetPlayerPosition(ResolveLinkedPlayerIndex(player)));
                bool inside = pos.x >= left && pos.y >= top && pos.x < right && pos.y < bottom;
                if (inside) {
                    playerInside = 1;
                    break;
                }
            } else {
                JGeometry::TVec3f pos(*(Vec*)GetPlayerPosition(ResolveLinkedPlayerIndex(player)));
                bool inside = pos.x >= left && pos.y >= top && pos.x < right && pos.y < bottom;
                if (inside) {
                    playerInside = 1;
                    break;
                }
            }
        }
    } else {
        JGeometry::TVec3f pos(*(Vec*)GetPlayerPosition(ResolveLinkedPlayerIndex(0)));
        bool inside = pos.x >= left && pos.y >= top && pos.x < right && pos.y < bottom;
        if (inside) {
            playerInside = 1;
        }
    }

    switch (*(s32*)(this_ + 0x230)) {
    case 0: // visible
        if (playerInside) {
            *(s32*)(this_ + 0x230) = 1;
        }
        break;
    case 1: // fading out
        if (*(u8*)(this_ + 0x240)) {
            // first entry: effects and sound, once
            SpawnParticleEffect(*(void**)(this_ + 0x4), this_ + 0xc, 0.5f, 0x564, 0, 0, 0, 0, 1);
            SpawnParticleEffect(*(void**)(this_ + 0x4), this_ + 0xc, 1.0f, 0x503, 1, 0, 0, 0, 1);
            Actor_PlaySound(this_, 0x30003, 0);
            *(u8*)(this_ + 0x240) = 0;
            *(u8*)(this_ + 0x11c) = 0;
        }
        if (*(u8*)(this_ + 0x241)) {
            *(s32*)(this_ + 0x244) -= 12;
            if (*(s32*)(this_ + 0x244) < 0) {
                *(s32*)(this_ + 0x244) = 0;
                *(s32*)(this_ + 0x230) = 2;
            }
        }
        if (!playerInside) {
            *(s32*)(this_ + 0x230) = 3;
        }
        break;
    case 2: // hidden
        if (!playerInside) {
            *(s32*)(this_ + 0x230) = 3;
        }
        break;
    case 3: // fading back in
        if (*(u8*)(this_ + 0x241) <= 0xff) { // always true
            *(s32*)(this_ + 0x244) += 12;
            if (*(s32*)(this_ + 0x244) >= 0xff) {
                *(s32*)(this_ + 0x244) = 0xff;
                *(s32*)(this_ + 0x230) = 0;
            }
        }
        if (playerInside) {
            *(s32*)(this_ + 0x230) = 1;
        }
        break;
    case 4:
        break;
    }
}

extern "C" void fn_802C9F48(u8* this_) {
    f32 fx;
    f32 fy;
    *(u32*)(this_ + 0x234) = *(u32*)(this_ + 0x90) & 0xff;
    *(u32*)(this_ + 0x238) = ((*(u32*)(this_ + 0x90) >> 8) & 0xff) + 1;
    *(u32*)(this_ + 0x23c) = ((*(u32*)(this_ + 0x90) >> 16) & 0xff) + 1;
    if (*(u32*)(this_ + 0x90) & 0x1000000) {
        this_[0x240] = 1;
    } else {
        this_[0x240] = 0;
    }
    if (*(u32*)(this_ + 0x90) & 0x2000000) {
        this_[0x241] = 1;
    } else {
        this_[0x241] = 0;
    }
    fy = (f32)((*(s32*)(this_ + 0x23c) << 3) >> 1) - 8.0f;
    fx = (f32)((*(s32*)(this_ + 0x238) << 3) >> 1) - 8.0f;
    *(f32*)(this_ + 0x60) = -fx;
    *(f32*)(this_ + 0x64) = -fy;
    *(f32*)(this_ + 0x68) = fx;
    *(f32*)(this_ + 0x6c) = fy;
    if (*(u32*)(this_ + 0x90) & 0x4000000) {
        this_[0x242] = 1;
        *(u32*)(this_ + 0x230) = 4;
    } else {
        this_[0x242] = 0;
        *(u32*)(this_ + 0x230) = 0;
    }
    *(u32*)(this_ + 0x244) = 0xff;
}

extern "C" {
void v02__5ActorFv();
void v04__5ActorFv();
void v05__5ActorFv();
void v07__5ActorFv();
void v08__5ActorFv();
void v09__5ActorFv();
void v10__5ActorFUlUl();
void v11__5ActorFv();
void v12__5ActorFv();
void v13__5ActorFv();
void v14__5ActorFv();
void v15__5ActorFv();
void v16__5ActorFv();
void v17__5ActorFiPf();
void v18__5ActorFiPf();

void* lbl_804A8EF8[] = {
    0,
    0,
    (void*)fn_802C9944,
    (void*)fn_802C9F48,
    (void*)v02__5ActorFv,
    (void*)fn_802C9BCC,
    (void*)v04__5ActorFv,
    (void*)v05__5ActorFv,
    (void*)FadingCover_Draw,
    (void*)v07__5ActorFv,
    (void*)v08__5ActorFv,
    (void*)v09__5ActorFv,
    (void*)v10__5ActorFUlUl,
    (void*)v11__5ActorFv,
    (void*)v12__5ActorFv,
    (void*)v13__5ActorFv,
    (void*)v14__5ActorFv,
    (void*)v15__5ActorFv,
    (void*)v16__5ActorFv,
    (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};
}

