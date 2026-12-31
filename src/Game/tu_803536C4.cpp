#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/Tutl.h"

struct FsaResourceManager {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void* getResource(u32 fourccType, const char* fileName); // slot 6 (+0x18)
};

extern "C" void Map_DrawSpriteFrame(void*, void*, void*, s32, f32, f32, DrawRec*);
extern u8* gGraphicsMgr;
extern u8* gGameContext;
extern "C" void* lbl_804ACC68[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" Actor* fn_803536C4(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_804ACC68;
        __dt__5ActorFv(p, 0);
        if (n > 0) operator delete(p);
    }
    return p;
}

#pragma opt_propagation off
// Draws a TUTL: first its top part (if it has one), raised by its kind and by the
// body's animation frame, then its body in the palette chosen by mColor. Only on
// the TV; nothing is drawn in GBA rooms.
extern "C" void Tutl_Draw(u8* p) {
    static const s32 topImages[8] = {1,5,9,13,17,21,25,29};
    static const s32 bodyImages[4] = {3,4,5,4};
    static const char resourceName[] = "enemy_both2_sob.bin";
    Tutl* self = (Tutl*)p;
    JGeometry::TVec3f unused = *(Vec*)&self->mPos;
    DrawRec rec;
    s32 image;
    rec.b2d = 1;
    rec.mLayer = 2;
    rec.mSubLayer = 1;
    if (self->mTopKind < TUTL_TOP_NONE) {
        JGeometry::TVec3f pos = *(Vec*)&self->mPos;
        pos.x -= 2.5f;
        switch (self->mTopKind) {
        case 2:
        case 3:
            pos.y += 3.0f;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            pos.y += 13.0f;
            break;
        }
        switch (self->mBodyFrame) {
        case 1:
        case 3:
            pos.y += 1.5f;
            break;
        case 2:
            pos.y += 2.5f;
            break;
        }
        image = self->mTopFrame + topImages[self->mTopKind];
        if (self->mRoom < TUTL_GBA_ROOM) {
            void* sprites = (*(FsaResourceManager**)(gGameContext + GAME_UI_ARCHIVE))->getResource('SOB ', resourceName);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &pos, sprites, image, 1.0f, 1.0f, &rec);
        }
    }
    switch (self->mColor) {
    case 0:
        rec.ids[2] = 2;
        break;
    case 1:
        rec.ids[2] = 3;
        break;
    case 2:
        rec.ids[2] = 4;
        break;
    case 3:
        rec.ids[2] = 9;
        break;
    }
    image = bodyImages[self->mBodyFrame] + TUTL_BODY_FIRST_IMAGE;
    if (self->mRoom < TUTL_GBA_ROOM) {
        void* sprites = (*(FsaResourceManager**)(gGameContext + GAME_UI_ARCHIVE))->getResource('SOB ', resourceName);
        Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &self->mPos, sprites, image, 1.0f, 1.0f, &rec);
    }
}
#pragma opt_propagation reset
extern "C" void fn_80353A50(u8* p) {
    ((JGeometry::TVec3f*)(p + 0xc))->add(*(JGeometry::TVec3f*)(p + 0x3c));
    if (*(f32*)(p + 0x254) - 32.0f > *(f32*)(p + 0xc)) {
        ((Actor*)p)->detach();
    }
    *(s32*)(p + 0x234) -= 1;
    *(s32*)(p + 0x238) -= 1;
    if (*(s32*)(p + 0x234) <= 0) {
        *(s32*)(p + 0x23c) += 1;
        *(s32*)(p + 0x23c) &= 3;
        *(s32*)(p + 0x234) = 9;
    }
    *(s32*)(p + 0x240) -= 1;
    if (*(s32*)(p + 0x240) <= 0) {
        *(s32*)(p + 0x244) += 1;
        *(s32*)(p + 0x244) &= 3;
        if (*(s32*)(p + 0x244) == 0) {
            u8* rng = gGameContext;
            *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            u32 bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
            *(s32*)(p + 0x240) = (s32)(60.0f * (*(f32*)&bits - 1.0f)) + 0x3c;
        } else {
            *(s32*)(p + 0x240) = 2;
        }
    }
}

extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void fn_80353B98(u8* p) {
    *(s32*)(p + 0x23c) = 0;
    *(s32*)(p + 0x234) = 9;
    *(s32*)(p + 0x238) = 300;
    *(u32*)(p + 0x248) = *(u32*)(p + 0x90) & 3;
    *(s32*)(p + 0x240) = 0x3c;
    *(s32*)(p + 0x244) = 0;
    *(u32*)(p + 0x24c) = (*(u32*)(p + 0x90) >> 4) & 0xf;
    *(bool*)(p + 0x250) = ((*(u32*)(p + 0x90) >> 8) & 3) != 0;
    if (*(bool*)(p + 0x250) == 0) {
        Actor_PlaySound(p, 0x50050, 0);
    } else {
        Actor_PlaySound(p, 0x50055, 0);
    }
    *(s32*)(p + 0x230) = 0;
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

void* lbl_804ACC68[] = {
    0, 0,
    (void*)fn_803536C4, (void*)fn_80353B98, (void*)v02__5ActorFv,
    (void*)fn_80353A50, (void*)v04__5ActorFv, (void*)v05__5ActorFv,
    (void*)Tutl_Draw, (void*)v07__5ActorFv, (void*)v08__5ActorFv,
    (void*)v09__5ActorFv, (void*)v10__5ActorFUlUl, (void*)v11__5ActorFv,
    (void*)v12__5ActorFv, (void*)v13__5ActorFv, (void*)v14__5ActorFv,
    (void*)v15__5ActorFv, (void*)v16__5ActorFv, (void*)v17__5ActorFiPf,
    (void*)v18__5ActorFiPf,
};
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
