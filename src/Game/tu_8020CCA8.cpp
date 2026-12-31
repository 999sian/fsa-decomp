#include "Game/RegionalOffsets.h"
#include "types.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry.h"
#include "Game/SinitPoolChain.h"
#include "Game/ItemBase.h"

extern "C" const f32 lbl_8053FA0C;
extern "C" u16 getMapCellType(void* p, u32 b);
static inline u16 getGroundType(u32 room, void* pos) {
    return getMapCellType(pos, room);
}
extern "C" u8 IsGbaRoom(u32 o);
extern "C" u8 fn_802DEB58();
extern "C" void Actor_PlaySound(void* a, u32 code, u32 z);


extern "C" u8* SpawnParticleEffect(int owner, const void* pos, f32 scale, int id, int a, int b, int c, int d, int e);

extern "C" bool fn_801E1D9C();
extern "C" u8 Thnk_CanHitPlayers(u8* o);
extern "C" void Actor_DrawShadow(s32 idx, f32* pos, u8* p3, u32 mask, u8* p5, u32 p6, u8* p7);
extern "C" void Actor_DrawSpriteShadow(u8* a, s32 b, f32* v, u8* rec);
extern "C" void Area_GbaToTvPos(f32* a, f32* b);
extern "C" void Map_DrawSpriteFrame(void* a, void* b, void* c, u32 d, f32 e, f32 f, void* g);
extern "C" int __float_epsilon[];
struct CCA8ResMgr {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void* get(u32 type, void* name);
};
extern "C" void Actor_SyncSpriteToGba(s32 x, s32 y, u8* v, s32 p, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern "C" u8 sEnemyBoth2SobFile_8020CCA8[];
extern "C" void* gGameContext;
extern "C" void* gGraphicsMgr;
extern "C" const f32 lbl_8053FA00;
extern "C" const f32 lbl_8053FA04;
extern "C" const f32 lbl_8053FA08;
extern "C" const f32 lbl_8053FA10;
extern "C" const f32 lbl_8053FA14;
// Draws the enemy's sprite (enemy_both2_sob.bin, frame +0x280 + 0xc0) unless its state (+0x248) is 0:
// scaled by +0x54 in state 0xe, with a shadow (none while in states 0xb-0xc over ground type 0x39),
// on the TV, on the GBA screen in room 8, and synced to the GBA.
extern "C" void Enemy8020_DrawSprite(u8* actor) {
    s32 frame;
    u8* self = actor;
    s32 shadowMask;
    if (*(s32*)(self + 0x248) != 0) {
        DrawRec rec;
        f32 scaleMtx[3][4];
        f32 gbaPos[3];
        rec.b2d = 1;
        if (*(s32*)(self + 0x248) == 0xe) {
            JGeometry::TVec3<f32>* scale = (JGeometry::TVec3<f32>*)(self + 0x54);
            if (scale->squared() <= lbl_8053FA00 * *(f32*)__float_epsilon) {
                return;
            }
            scaleMtx[0][3] = lbl_8053FA04;
            scaleMtx[1][3] = lbl_8053FA04;
            scaleMtx[2][3] = lbl_8053FA04;
            f32 scaleY = scale->y;
            scaleMtx[0][0] = scale->x;
            scaleMtx[0][1] = lbl_8053FA04;
            scaleMtx[0][2] = lbl_8053FA04;
            scaleMtx[1][0] = lbl_8053FA04;
            scaleMtx[1][1] = scaleY;
            scaleMtx[1][2] = lbl_8053FA04;
            scaleMtx[2][0] = lbl_8053FA04;
            scaleMtx[2][1] = lbl_8053FA04;
            scaleMtx[2][2] = scale->z;
            rec.w18 = scaleMtx;
        }
        shadowMask = 7;
        frame = *(s32*)(self + 0x280) + 0xc0;
        if (Thnk_CanHitPlayers(self) != 0 && getMapCellType(self + 0xc, *(u32*)(self + 4)) == 0x39) {
            shadowMask = 0;
        }
        if (*(u32*)(self + 0x138) == 0) {
            Actor_DrawShadow(*(s32*)(self + 4), (f32*)(self + 0xc), rec.ids, shadowMask, sEnemyBoth2SobFile_8020CCA8, frame, 0);
        }
        if (*(s32*)(self + 4) < 8) {
            void* sprites = ((CCA8ResMgr*)*(void**)((u8*)gGameContext + GAME_UI_ARCHIVE))->get('SOB ', sEnemyBoth2SobFile_8020CCA8);
            Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), self + 0xc, sprites, frame, lbl_8053FA08, lbl_8053FA08, rec.ids);
        }
        if (*(s32*)(self + 4) == 8) {
            Area_GbaToTvPos((f32*)(self + 0xc), gbaPos);
            Actor_DrawSpriteShadow(sEnemyBoth2SobFile_8020CCA8, frame, gbaPos, rec.ids);
        }
        Actor_SyncSpriteToGba(*(s32*)(self + 0x198), *(s32*)(self + 4), self + 0xc, frame, 0, 2, -1, 1, 0, 0);
    }
}

#pragma optimization_level 2
extern "C" void fn_8020CF7C(const Actor* o) {
    SpawnParticleEffect(o->field_04, (void*)&o->field_0C, lbl_8053FA08, 0x48d, 0, 0, 0, 0, 1);
}
#pragma optimization_level 4
extern "C" void fn_8020CFC4(const Actor* o) {
    switch (getMapCellType((void*)&o->field_0C, o->field_04)) {
    case 0xd:
        SpawnParticleEffect(o->field_04, &o->field_0C, lbl_8053FA0C, 0x3d0, 0, 1, 0, 0, 1);
        SpawnParticleEffect(o->field_04, &o->field_0C, lbl_8053FA08, 0x15b, 0, 1, 0, 0, 1);
        SpawnParticleEffect(o->field_04, &o->field_0C, lbl_8053FA08, 0x15c, -1, 0, 0, 0, 1);
        Actor_PlaySound((void*)o, 0x30022, 0);
        break;
    case 0xe:
        if (IsGbaRoom(o->field_04)) {
            Actor_PlaySound((void*)o, 0x4003e, 0);
        } else {
            SpawnParticleEffect(o->field_04, &o->field_0C, lbl_8053FA08, 0x2a9, -1, 0, 0, 0, 1);
            SpawnParticleEffect(o->field_04, &o->field_0C, lbl_8053FA08, 0x2aa, 0, 1, 0, 0, 1);
            if (fn_802DEB58()) {
                Actor_PlaySound((void*)o, 0x30022, 0);
            } else {
                Actor_PlaySound((void*)o, 0x5005f, 0);
            }
        }
        break;
    default:
        Actor_PlaySound((void*)o, 0x4003e, 0);
        break;
    }
}
#pragma optimization_level reset
extern const f32 lbl_8053FA08;
extern "C" u16 getMapCellType(void* p, u32 b);
extern "C" u8 fn_80224B88(void* p, u32 b);
extern "C" u8 fn_8022517C(void* p, u32 b);
extern "C" u8 fn_80224E88(void* p, u32 b);
extern "C" void Actor_PlaySound(void* a, u32 code, u32 z);
#pragma optimization_level 4
extern "C" void fn_8020D16C(const Actor* o) {
    if (getMapCellType((void*)&o->field_0C, o->field_04) == 0x39) {
        SpawnParticleEffect(o->field_04, &o->field_0C, lbl_8053FA08, 0x15b, 0, 1, 0, 0, 1);
        SpawnParticleEffect(o->field_04, &o->field_0C, lbl_8053FA08, 0x15c, -1, 0, 0, 0, 1);
        Actor_PlaySound((void*)o, 0x400e0, 0);
    } else if (fn_80224B88((void*)&o->field_0C, o->field_04)) {
        Actor_PlaySound((void*)o, 0x400e1, 0);
    } else if (fn_8022517C((void*)&o->field_0C, o->field_04)) {
        Actor_PlaySound((void*)o, 0x400df, 0);
    } else if (fn_80224E88((void*)&o->field_0C, o->field_04)) {
        Actor_PlaySound((void*)o, 0x50071, 0);
    } else {
        Actor_PlaySound((void*)o, 0x4004f, 0);
    }
}
#pragma optimization_level reset
extern "C" void fn_8020D2AC(const u8* o) {
    Vec pos;
    JGeometry::setTVec3f((const f32*)(o + 0xc), &pos.x);
    pos.y -= 26.0f;
    if (!fn_801E1D9C()) {
        switch (*(const s32*)(o + 0x98)) {
        case 0: pos.x += 6.0f; break;
        case 1: pos.x -= 6.0f; break;
        }
    }
    SpawnParticleEffect(*(const u32*)(o + 4), &pos, 1.0f, 0x33a, 0, 1, 0, 0, 1);
}


#pragma opt_propagation reset


