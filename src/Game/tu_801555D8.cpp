#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/Actor.h"
#include "Game/SinitPoolChain.h"
#include "Game/ItemBase.h"
#define Vec SDKVec
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/Slr2.h"
#include "Game/GameContext.h"
#undef Vec

class ActorResMgr {
public:
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};

extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern void* lbl_804A00C8[];
extern f32 lbl_8053D378;
extern f32 lbl_8053D39C;
extern "C" void __dt__5ActorFv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" s32 DirectionToAngle(u32 x);
extern "C" u16 getMapCellType(void* p, s32 b);
extern "C" u8 fn_802DE9A0(void);
extern "C" const f32 sincosTable___5JMath[];
extern f32 lbl_8053D388;
extern f32 lbl_8053D3D8;
extern f32 lbl_8053D37C, lbl_8053D380, lbl_8053D38C, lbl_8053D390, lbl_8053D394, lbl_8053D3C0;
extern f32 lbl_8053D3A4, lbl_8053D3C4, lbl_8053D3F4, lbl_8053D3FC, lbl_8053D410, lbl_8053D414;
extern f32 lbl_8053D418, lbl_8053D41C;
extern void* gGameContext;
extern s32 lbl_8053AB50;
f32 lbl_8049FDA8[8] = { -5.0f, 21.0f, 5.0f, 21.0f, -8.0f, 23.0f, 10.0f, 18.0f };
u32 lbl_8049FDC8[8] = { 12, 4, 12, 1, 12, 6, 12, 2 };
s32 lbl_8049FDE8[16] = { 0, 1, 2, 0, 5, 6, 7, 5, 10, 11, 12, 10, 15, 16, 17, 15 };
s32 lbl_8049FE28[4] = { 40, 8, 8, 0 };
s32 lbl_8049FE38[16] = { 0, 3, 0, 4, 5, 8, 5, 9, 10, 13, 10, 14, 15, 18, 15, 19 };
s32 lbl_8049FE78[16] = { 0, 3, 0, 2, 1, 3, 1, 2, 2, 1, 2, 0, 3, 1, 3, 0 };
s32 lbl_8049FEB8[16] = { 0, 1, 0, 2, 8, 9, 8, 10, 16, 17, 16, 18, 24, 25, 24, 26 };
s32 lbl_8049FEF8[4] = { 6, 8, 6, 8 };
s32 lbl_8049FF08[4] = { 16, 24, 8, 0 };
s32 lbl_8049FF18[16] = { 0, 6, 0, 7, 8, 14, 8, 15, 16, 22, 16, 23, 24, 30, 24, 31 };
s32 lbl_8049FF58[16] = { 0, 3, 0, 2, 1, 3, 1, 2, 2, 1, 2, 0, 3, 1, 3, 0 };
s32 lbl_8049FF98[16] = { 0, 3, 4, 5, 8, 11, 12, 13, 16, 19, 20, 21, 24, 27, 28, 29 };
s32 lbl_8049FFD8[12] = { 66, 250, 87, 250, 68, 105, 84, 105, 90, 90, 63, 90 };
f32 lbl_804A0008[24][2] = {
    { 777.0f, 0.0f }, { -1.5f, 0.0f }, { 0.0f, 2.7f }, { -0.35f, -1.5f },
    { 1.5f, 0.0f }, { 777.0f, 0.0f }, { 0.0f, 2.7f }, { 0.0f, -1.5f },
    { 1.7f, 0.0f }, { -2.0f, 0.0f }, { 0.12f, 1.0f }, { 0.0f, -1.2f },
    { 2.0f, 0.0f }, { -1.7f, 0.0f }, { 0.15f, 1.0f }, { 0.0f, -1.2f },
    { 1.36f, 0.0f }, { -1.2f, 0.0f }, { 0.0f, 2.0f }, { -0.2f, -0.7f },
    { 1.2f, 0.0f }, { -1.36f, 0.0f }, { 0.0f, 2.0f }, { -0.2f, -0.7f },
};
extern char gGameSharedState[];
extern "C" double sin(double x);
extern "C" double cos(double x);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Map_DrawSpriteFrame(void*, void*, void*, s32, f32, f32, DrawRec*);
extern const char lbl_80465E00[];
extern const char lbl_80465E14[];
extern u8* gGraphicsMgr;
extern const f32 lbl_8053D384;
static inline f32 fn_mulF32(f32 a, f32 b) {
    return a * b;
}
extern "C" void fn_801555D8(char* enemy) {
    // Draw the enemy sprite with its current rotation and scale, adding a second sprite for variant 3.
    if (*(u16*)(enemy + 0x94) == 2) {
        return;
    }
    if (*(s32*)(enemy + 0x278) != 0) {
        return;
    }
    DrawRec draw;
    f32 transform[3][4];
    f32 sinXSinY;
    f32 cosZ;
    f32 cosXSinZ, rot00, rot10, rot20, rot01, rot11, rot21, rot02, rot12, rot22;
    f32 cosXCosZ;
    f32 sinX;
    f32 sinY;
    f32 sinZ;
    f32 cosX;
    f32 cosY;
    f32 angleY;
    f32 scale;
    transform[0][3] = 0.0f;
    transform[1][3] = 0.0f;
    transform[2][3] = 0.0f;
    if (*(s32*)(gGameSharedState + SHARED_STAGE) == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 3 && *(u32*)(enemy + 0x90) == 2) {
        draw.ids[2] = 4;
    }
    if (*(s32*)(enemy + 0x230) == 0xd) {
        angleY = *(f32*)(enemy + 0x29c);
        scale = *(f32*)(enemy + 0x2a0);
        sinX = (f32)sin(lbl_8053D378);
        sinY = (f32)sin(angleY);
        sinZ = (f32)sin(lbl_8053D378);
        cosX = (f32)cos(lbl_8053D378);
        cosY = (f32)cos(angleY);
        cosZ = (f32)cos(lbl_8053D378);
        draw.w18 = transform;
        cosXCosZ = cosX * cosZ;
        sinXSinY = sinX * sinY;
        cosXSinZ = cosX * sinZ;
        rot00 = cosY * cosZ;
        rot10 = cosY * sinZ;
        rot20 = -sinY;
        rot01 = sinXSinY * cosZ - cosXSinZ;
        rot11 = sinXSinY * sinZ + cosXCosZ;
        rot21 = sinX * cosY;
        rot02 = cosXCosZ * sinY + sinX * sinZ;
        rot12 = cosXSinZ * sinY - sinX * cosZ;
        rot22 = cosX * cosY;
        transform[0][0] = scale * rot00;
        transform[1][0] = scale * rot10;
        transform[2][0] = scale * rot20;
        transform[0][1] = scale * rot01;
        transform[1][1] = scale * rot11;
        transform[2][1] = scale * rot21;
        transform[0][2] = scale * rot02;
        transform[1][2] = scale * rot12;
        transform[2][2] = scale * rot22;
        if (*(u32*)(enemy + 0x90) == 2) {
            Actor_DrawSprite(enemy, lbl_80465E00, *(s32*)(enemy + 0x274) + 0x114, &draw, 0, lbl_8053D37C, lbl_8053D37C);
            return;
        }
        if (*(f32*)(enemy + 0x29c) == lbl_8053D378) {
            s32 frame = *(s32*)(enemy + 0x274) + 0x4f;
            if (*(s32*)(enemy + 0x4) < 8) {
                void* sprites = (*(ActorResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE))->vf18('SOB ', lbl_80465E00);
                Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), enemy + 0xc, sprites, frame, lbl_8053D37C, lbl_8053D37C, &draw);
            }
        } else {
            s32 frame = *(s32*)(enemy + 0x274) + 0x8f;
            if (*(s32*)(enemy + 0x4) < 8) {
                void* sprites = (*(ActorResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE))->vf18('SOB ', lbl_80465E14);
                Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), enemy + 0xc, sprites, frame, lbl_8053D37C, lbl_8053D37C, &draw);
            }
        }
        return;
    }
    if (*(u32*)(enemy + 0x90) == 3) {
        f32 scale = *(f32*)(enemy + 0x298);
        transform[0][0] = scale;
        transform[0][1] = lbl_8053D378;
        transform[0][2] = lbl_8053D378;
        transform[1][0] = lbl_8053D378;
        transform[1][1] = scale;
        transform[1][2] = lbl_8053D378;
        transform[2][0] = lbl_8053D378;
        transform[2][1] = lbl_8053D378;
        transform[2][2] = scale;
        draw.w18 = transform;
    }
    if (*(u32*)(enemy + 0x90) == 2) {
        Actor_DrawSprite(enemy, lbl_80465E00, *(s32*)(enemy + 0x274) + 0x114, &draw, 0, lbl_8053D37C, lbl_8053D37C);
    } else if (*(u32*)(enemy + 0x90) != 3) {
        Actor_DrawSprite(enemy, lbl_80465E00, *(s32*)(enemy + 0x274) + 0x4f, &draw, 0, lbl_8053D37C, lbl_8053D37C);
    }
    if (*(u32*)(enemy + 0x90) == 3) {
        const JGeometry::TVec3f savedPos = *(JGeometry::TVec3f*)(enemy + 0xc);
        ((Vec*)(enemy + 0xc))->y = ((Vec*)(enemy + 0xc))->y - lbl_8053D380;
        Actor_DrawSprite(enemy, lbl_80465E00, *(s32*)(enemy + 0x274) + 0x4f, &draw, -1, 1.0f, 1.0f);
        ((Vec*)(enemy + 0xc))->x = savedPos.x;
        ((Vec*)(enemy + 0xc))->y = savedPos.y;
        ((Vec*)(enemy + 0xc))->z = savedPos.z;
        f32 scale = lbl_8053D384;
        transform[0][0] = scale;
        transform[0][1] = lbl_8053D378;
        transform[0][2] = lbl_8053D378;
        transform[1][0] = lbl_8053D378;
        transform[1][1] = scale;
        transform[1][2] = lbl_8053D378;
        transform[2][0] = lbl_8053D378;
        transform[2][1] = lbl_8053D378;
        transform[2][2] = scale;
        draw.w18 = transform;
        if (*(s32*)(enemy + 0x4) < 8) {
            void* sprites = (*(ActorResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE))->vf18('SOB ', lbl_80465E00);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), enemy + 0xc, sprites, 0x6f, lbl_8053D37C, lbl_8053D37C, &draw);
        }
    }
}

class OctorokActor : public Actor {
public:
    virtual s32 v19();
};

extern "C" void* GetAreaManager(void);
extern "C" u8 fn_802DCD0C(void* areaManager);
extern "C" void fn_801583D4(void* thisObj, f32 x, f32 y, f32 z);
extern "C" void fn_801583E4(f32* dst, const f32* src);
extern "C" f32 fn_80154744(void);
extern "C" f32 fn_80154378(f32);
extern "C" void fn_80154590(void*, f32, f32, f32, f32);
extern "C" s32 fn_801F2718(void*, u32);
struct OctorokXY {
    OctorokXY(f32 x, f32 y) {
        coords[0] = x;
        coords[1] = y;
    }
    f32 coords[2];
};
extern "C" u16 fn_80226998(f32* p, u32 layer);
extern "C" u8 fn_8022517C(void* p, s32 layer);
extern "C" u8 fn_802DEB58(void);
extern "C" s32 ActorPool_ListOfTypeInRoom(void* pool, u32 type, s32 room, char** out, s32 exceptId);
extern "C" s32 ClassifyBamAngleToQuadrant(u16 angle);
extern "C" s32 Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" void ApproachClamped(f32*, f32, f32, f32);
extern "C" void Actor_HitOverlappingPlayers(void*, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void* SpawnParticleEffect(s32, void*, s32, s32, s32, s32, s32, s32, f32);
extern "C" s32 fn_801F3D94(void*, s32);
extern "C" u8 Actor_ResolveTerrainCollision(void*, s32, s32);
extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" u8 fn_801F2FAC(void*);
extern "C" u8 fn_801F2DB4(void*, u32, u32, s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" f32* GetPlayerPosition(s32);
extern f32 lbl_8049FDA8[];
extern f32 lbl_8053D398, lbl_8053D3A0, lbl_8053D3A8, lbl_8053D3AC, lbl_8053D3B0, lbl_8053D3B4;
extern f32 lbl_8053D3B8, lbl_8053D3BC, lbl_8053D3C8, lbl_8053D3CC, lbl_8053D3D0, lbl_8053D3D4;
extern f32 lbl_8053D3DC, lbl_8053D3E0, lbl_8053D3E4, lbl_8053D3E8, lbl_8053D3EC, lbl_8053D3F0;
extern f32 lbl_8053D3F8, lbl_8053D400, lbl_8053D404;
struct OctorokBombVelocity : JGeometry::TVec3f {
    OctorokBombVelocity(f32 x, f32 y, f32 z) { fn_801583D4(this, x, y, z); }
};

extern "C" void fn_80155B44(char* actor) {
    char* list[1024];
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    JGeometry::TVec3<f32> shotVel;
    JGeometry::TVec3<f32> bombVel;
    u16 angle = 0;
    f32 dist = lbl_8053D378;
    u8 hit = 0;
    int allowPush = true;
    char* o;
    s32 idx;
    s32 i;
    s32 n;
    char* self = actor;
    int dir = 0;

    if (*(u16*)(self + 0x94) == 2) {
        if (*(u16*)(self + 0x2aa) == 0xffff) {
            if (!fn_802DCD0C(GetAreaManager())) {
                const u32 room = ((Actor*)self)->mRoom;
                OctorokXY xy(*(f32*)(self + 0xc), *(f32*)(self + 0x10));
                *(u16*)(self + 0x2aa) = fn_80226998(xy.coords, room);
            }
            return;
        } else {
            const u32 room = ((Actor*)self)->mRoom;
            OctorokXY xy(*(f32*)(self + 0xc), *(f32*)(self + 0x10));
            if (*(u16*)(self + 0x2aa) == fn_80226998(xy.coords, room)) {
                return;
            }
            *(s32*)(self + 0x254) = 0x28;
            *(u16*)(self + 0x94) = 0;
        }
    }
    if (*(s32*)(self + 0x254) == 1) {
        *(u32*)(self + 0xb0) = 0x12205;
        if (*(u32*)(self + 0x90) == 3) {
            *(u32*)(self + 0xb0) = 0x12202;
        }
    }
    const u32 mode = *(u32*)(self + 0x90);
    if (mode == 3 && (s32)getMapCellType(self + 0xc, *(s32*)(self + 0x4)) != 0x21 &&
        !fn_8022517C(self + 0xc, *(s32*)(self + 0x4))) {
        *(f32*)(self + 0x298) = lbl_8053D37C;
        *(s32*)(self + 0x278) = 0;
        *(u16*)(self + 0x94) = 0;
        *(u32*)(self + 0xb0) = 0x12205;
        *(u32*)(self + 0x90) = 0;
        *(s32*)(self + 0xbc) = 2;
        *(s32*)(self + 0xb8) = 1;
        *(s32*)(self + 0x230) = 0;
    }
    if (*(s32*)(self + 0x230) != 8 && *(s32*)(self + 0x230) != 0xb) {
        if (*(u32*)(self + 0x90) == 3) {
            allowPush = false;
        }
    } else {
        allowPush = false;
    }
    if (fn_801F3D94(self, (u8)(s16)allowPush) != 0) {
        if (*(u32*)(self + 0x90) == 3) {
            *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = 0.0f;
            *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
        }
        if (((OctorokActor*)self)->v19() == 0) {
            Actor_ResolveTerrainCollision(self, 0, 0);
        }
        return;
    }
    if (*(s32*)(self + 0x230) != 8 && *(s32*)(self + 0x230) != 0xb) {
        if (*(s32*)(self + 0x254) == 0) {
            u32 kind = 'NULL';
            if (*(u32*)(self + 0x90) == 2 && *(s32*)(self + 0x258) == 0 && *(s32*)(self + 0x284) < 0) {
                const f32 pickupMin = lbl_8053D388;
                const f32 pickupMax = lbl_8053D38C;
                fn_80154590(self + 0x60, pickupMin, pickupMin, pickupMax, pickupMax);
                const s32 handle = fn_801F2718(self, 'HBMB');
                const f32 normalMin = lbl_8053D390;
                const f32 normalMax = lbl_8053D394;
                *(s32*)(self + 0x284) = handle;
                fn_80154590(self + 0x60, normalMin, normalMin, normalMax, normalMax);
                idx = *(s32*)(self + 0x284);
                if (idx >= 0) {
                    o = (char*)ActorPool_GetByHandle(GetActorPool(), idx);
                    if (o != 0) {
                        if (*(s32*)(o + 0x238) != 0 && *(u16*)(o + 0x94) == 0) {
                            const f32 dx = *(f32*)(o + 0xc) - *(f32*)(self + 0xc);
                            const f32 dy = *(f32*)(o + 0x10) - *(f32*)(self + 0x10);
                            const f32 heading = JMath::atanTable_.atan2_(dx, dy);
                            const u16 bombAngle = (s32)(heading * lbl_8053D398);
                            *(s32*)(self + 0x98) = ClassifyBamAngleToQuadrant(bombAngle);
                            fn_801583E4(&pos.x, (f32*)(self + 0xc));
                            pos.x += lbl_8049FDA8[*(s32*)(self + 0x98) * 2];
                            pos.z += lbl_8049FDA8[*(s32*)(self + 0x98) * 2 + 1];
                            *(JGeometry::TVec3f*)(o + 0x3c) = OctorokBombVelocity(0.0f, 0.0f, 0.0f);
                            *(JGeometry::TVec3<f32>*)(o + 0xc) = pos;
                            *(u32*)(o + 0x90) = 6;
                            *(s32*)(o + 0x24c) = 0;
                            *(s32*)(o + 0x238) = 200;
                            *(s32*)(o + 0x240) = 50;
                            *(s32*)(o + 0x230) = 0;
                            *(s32*)(self + 0x238) = 0;
                            *(s32*)(self + 0x23c) = 0;
                            *(s32*)(self + 0x25c) = 1;
                            *(s32*)(self + 0x260) = 1;
                            *(s32*)(self + 0x258) = 20;
                            kind = 'HBMB';
                        } else {
                            *(s32*)(self + 0x284) = -1;
                        }
                    } else {
                        *(s32*)(self + 0x284) = -1;
                    }
                }
            }
            if (*(s32*)(self + 0x290) != 2 && *(s32*)(self + 0x290) != 3 && *(s32*)(self + 0x290) != 4 && *(s32*)(self + 0x290) != 5) {
                if (fn_801F2FAC(self) || fn_801F2DB4(self, 'NULL', kind, 0)) {
                    if (*(s32*)(self + 0x108) <= 0) {
                        *(s32*)(self + 0xbc) = 2;
                    }
                    if (*(u32*)(self + 0x90) == 3) {
                        *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = 0.0f;
                        *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
                        Actor_ResolveTerrainCollision(self, 0, 0);
                        return;
                    }
                    if (*(s32*)(self + 0x230) != 3 && *(s32*)(self + 0x230) != 0xc && *(s32*)(self + 0x230) != 0xd &&
                        *(s32*)(self + 0x230) != 4 && *(u32*)(self + 0x90) != 2) {
                        *(s32*)(self + 0x230) = 3;
                    }
                    idx = *(s32*)(self + 0x284);
                    if (idx >= 0) {
                        o = (char*)ActorPool_GetByHandle(GetActorPool(), idx);
                        if (o != 0) {
                            *(JGeometry::TVec3f*)(o + 0x3c) = OctorokBombVelocity(0.0f, 0.0f, lbl_8053D39C);
                        }
                        *(s32*)(self + 0x284) = -1;
                    }
                    Actor_ResolveTerrainCollision(self, 0, 0);
                    return;
                }
            }
        }
    } else {
        if (fn_801F2DB4(self, 'BLZE', 'NULL', 0)) {
            Actor_ResolveTerrainCollision(self, 0, 0);
            return;
        }
    }
    if (*(s32*)(self + 0x230) != 0xc && *(s32*)(self + 0x230) != 0xd) {
        Actor_FindNearestPlayer(self, *(s32*)(self + 0x198), &angle, (s32*)&dir, &dist, (s32*)(self + 0x268), 0, 0);
        if (dir == -1) {
            if (*(s32*)(self + 0x230) == 3 || *(s32*)(self + 0x230) == 4) {
                *(s32*)(self + 0x230) = 0;
            }
            if (*(s32*)(self + 0x230) == 9) {
                *(s32*)(self + 0x230) = 0xb;
            }
        }
        ApproachClamped((f32*)(self + 0x3c), *(f32*)(self + 0x2ac), 0.3f, 1.0f);
        ApproachClamped((f32*)(self + 0x40), *(f32*)(self + 0x2b0), 0.3f, 1.0f);
        JMathInlineVEC::PSVECAdd((SDKVec*)(self + 0xc), (SDKVec*)(self + 0x3c), (SDKVec*)(self + 0xc));
        if (*(f32*)(self + 0x298) > 0.2f) {
            Actor_HitOverlappingPlayers(self, -100, -1, 1);
        }
        if (*(s32*)(self + 0x9c) >= 0) {
            Actor_PlaySound(self, 0x40010, 0);
        }
        if (*(s32*)(self + 0x230) == 0 || *(s32*)(self + 0x230) == 4 || *(s32*)(self + 0x230) == 5) {
            hit = Actor_ResolveTerrainCollision(self, 0, 0);
        }
    }
    switch (*(s32*)(self + 0x230)) {
    case 0:
        if (hit && *(s32*)(self + 0x24c) == 0) {
            *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
            *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = 0.0f;
            *(s32*)(self + 0x238) = 8;
            *(s32*)(self + 0x98) += 1;
            *(s32*)(self + 0x98) &= 3;
            *(s32*)(self + 0x274) = lbl_8049FF08[*(s32*)(self + 0x98)];
            *(s32*)(self + 0x230) = 1;
        } else if (*(s32*)(self + 0x23c) == 0) {
            *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
            *(s32*)(self + 0x25c) = 0;
            *(s32*)(self + 0x260) = (s32)(lbl_8053D3A8 * fn_80154744()) + 1;
            *(s32*)(self + 0x238) = 8;
            *(s32*)(self + 0x230) = 2;
        } else {
            if (*(s32*)(self + 0x238) == 0) {
                *(s32*)(self + 0x25c) += 1;
                *(s32*)(self + 0x25c) &= 3;
                *(s32*)(self + 0x238) = lbl_8049FEF8[*(s32*)(self + 0x25c)];
            }
            *(s32*)(self + 0x274) = lbl_8049FEB8[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)];
            if (*(s32*)(self + 0x280) >= 0 && *(s32*)(self + 0x288) == 1) {
                *(s32*)(self + 0x230) = 3;
            }
            if (*(s32*)(self + 0x240) == 0 && dir == *(s32*)(self + 0x98) && dist <= lbl_8053D3AC) {
                *(s32*)(self + 0x230) = 3;
            }
        }
        break;
    case 1:
        if (*(s32*)(self + 0x238) == 0) {
            switch (*(s32*)(self + 0x98)) {
            case 0:
                *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2a4);
                *(f32*)(self + 0x2b0) = 0.0f;
                *(f32*)(self + 0x2b4) = 0.0f;
                break;
            case 1:
                *(f32*)(self + 0x2ac) = -*(f32*)(self + 0x2a4);
                *(f32*)(self + 0x2b0) = 0.0f;
                *(f32*)(self + 0x2b4) = 0.0f;
                break;
            case 2: {
                f32 speed = *(f32*)(self + 0x2a4);
                *(f32*)(self + 0x2ac) = 0.0f;
                *(f32*)(self + 0x2b0) = speed;
                *(f32*)(self + 0x2b4) = 0.0f;
                break;
            }
            case 3: {
                f32 speed = -*(f32*)(self + 0x2a4);
                *(f32*)(self + 0x2ac) = 0.0f;
                *(f32*)(self + 0x2b0) = speed;
                *(f32*)(self + 0x2b4) = 0.0f;
                break;
            }
            }
            *(s32*)(self + 0x25c) = 0;
            *(s32*)(self + 0x238) = 20;
            if (*(s32*)(self + 0x23c) < 10) {
                *(s32*)(self + 0x23c) = 10;
            }
            *(s32*)(self + 0x24c) = 10;
            *(s32*)(self + 0x230) = 0;
        }
        break;
    case 2:
        if (*(s32*)(self + 0x238) == 0) {
            *(s32*)(self + 0x25c) += 1;
            *(s32*)(self + 0x25c) &= 3;
            *(s32*)(self + 0x238) = 0xf;
            if (*(s32*)(self + 0x260) <= 0) {
                if ((*(s32*)(self + 0x98) & 2) == 0) {
                    if (fn_80154744() < 0.5f) {
                        *(s32*)(self + 0x98) = 2;
                    } else {
                        *(s32*)(self + 0x98) = 3;
                    }
                } else {
                    if (fn_80154744() < 0.5f) {
                        *(s32*)(self + 0x98) = 0;
                    } else {
                        *(s32*)(self + 0x98) = 1;
                    }
                }
                switch (*(s32*)(self + 0x98)) {
                case 0:
                    *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2a4);
                    *(f32*)(self + 0x2b0) = 0.0f;
                    *(f32*)(self + 0x2b4) = 0.0f;
                    break;
                case 1:
                    *(f32*)(self + 0x2ac) = -*(f32*)(self + 0x2a4);
                    *(f32*)(self + 0x2b0) = 0.0f;
                    *(f32*)(self + 0x2b4) = 0.0f;
                    break;
                case 2: {
                    f32 speed = *(f32*)(self + 0x2a4);
                    *(f32*)(self + 0x2ac) = 0.0f;
                    *(f32*)(self + 0x2b0) = speed;
                    *(f32*)(self + 0x2b4) = 0.0f;
                    break;
                }
                case 3: {
                    f32 speed = -*(f32*)(self + 0x2a4);
                    *(f32*)(self + 0x2ac) = 0.0f;
                    *(f32*)(self + 0x2b0) = speed;
                    *(f32*)(self + 0x2b4) = 0.0f;
                    break;
                }
                }
                *(s32*)(self + 0x23c) = (s32)(lbl_8053D3B4 * fn_80154744()) + 0x32;
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x238) = 8;
                *(s32*)(self + 0x230) = 0;
            } else if (*(s32*)(self + 0x25c) == 0) {
                *(s32*)(self + 0x260) = *(s32*)(self + 0x260) - 1;
            }
        }
        if (dir == lbl_8049FF58[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)] && dist <= lbl_8053D3AC) {
            *(s32*)(self + 0x230) = 3;
        }
        *(s32*)(self + 0x274) = lbl_8049FF18[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)];
        break;
    case 3:
        *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
        *(s32*)(self + 0x25c) = 0;
        *(s32*)(self + 0x260) = 0;
        *(s32*)(self + 0x264) = 0;
        *(s32*)(self + 0x268) = 0;
        *(s32*)(self + 0x26c) = 0;
        *(s32*)(self + 0x270) = 0;
        *(s32*)(self + 0x238) = 0;
        *(s32*)(self + 0x23c) = 20;
        fn_801583E4(&pos.x, (f32*)(self + 0xc));
        pos.y -= lbl_8053D3B8;
        SpawnParticleEffect(*(s32*)(self + 0x4), &pos, 0x33b, 0, 1, 0, 0, 1, 1.0f);
        Actor_PlaySound(self, 0x40063, 0);
        Actor_PlaySound(self, 0x40009, 0);
        *(s32*)(self + 0x23c) = (s32)(lbl_8053D3BC * fn_80154744()) + 250;
        *(s32*)(self + 0x240) = (s32)(lbl_8053D3C0 * ((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744())) + 70;
        if (dir != -1) {
            *(s32*)(self + 0x98) = dir;
        }
        *(s32*)(self + 0x264) = 0;
        if (*(s32*)(self + 0x98) == 0) {
            *(s32*)(self + 0x264) = 0xc000;
        } else if (*(s32*)(self + 0x98) == 1) {
            *(s32*)(self + 0x264) = 0x4000;
        } else if (*(s32*)(self + 0x98) == 2) {
            *(s32*)(self + 0x264) = 0x8000;
        }
        *(f32*)(self + 0x294) = 1.5f * *(f32*)(self + 0x2a4) + 0.2f * fn_80154744();
        *(s32*)(self + 0x230) = 4;
        if (*(s32*)(self + 0x280) == -2) {
            *(s32*)(self + 0x240) = (s32)(lbl_8053D3AC * fn_80154744()) + 150;
            *(s32*)(self + 0x230) = 5;
            break;
        }
    case 4:
        if (*(s32*)(self + 0x280) >= 0 && *(s32*)(self + 0x288) == 1) {
            *(s32*)(self + 0x240) = 20;
            *(s32*)(self + 0x244) = 20;
        }
        if (hit) {
            *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = 0.0f;
            *(s32*)(self + 0x264) += 0x4000;
            *(s32*)(self + 0x264) &= 0xf000;
        }
        if (*(s32*)(self + 0x250) == 0 && *(s32*)(self + 0x268) >= 0 && Player_IsEnabled(*(s32*)(self + 0x268))) {
            if (dir != -1) {
                *(s32*)(self + 0x98) = dir;
            }
            f32 s = JMath::sincosTable_.sinShort(*(s32*)(self + 0x264));
            f32* p = GetPlayerPosition(*(s32*)(self + 0x268));
            f32 targetX = p[0];
            targetX += s * 70.0f;
            f32 dx = *(f32*)(self + 0xc) - targetX;
            f32 c = JMath::sincosTable_.cosShort(*(s32*)(self + 0x264));
            p = GetPlayerPosition(*(s32*)(self + 0x268));
            f32 targetY = p[1];
            targetY = 70.0f * c + targetY;
            f32 dy = *(f32*)(self + 0x10) - targetY;
            dist = fn_80154378(dx * dx + dy * dy);
            {
                f32 heading = JMath::atanTable_.atan2_(-dx, -dy);
                heading = heading * lbl_8053D398;
                angle = (s32)heading;
            }
            if (dir != -1) {
                *(s32*)(self + 0x98) = dir;
            }
            idx = *(s32*)(self + 0x280);
            if (idx >= 0 && *(s32*)(self + 0x288) == 1) {
                o = (char*)ActorPool_GetByHandle(GetActorPool(), idx);
                if (o != 0) {
                    f32 ey;
                    f32 ex = *(f32*)(o + 0xc) - *(f32*)(self + 0xc);
                    ey = *(f32*)(o + 0x10) - *(f32*)(self + 0x10);
                    *(s32*)(self + 0x250) = (s32)((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744()) + 20;
                    if (fn_80154378(ex * ex + ey * ey) > lbl_8053D3CC) {
                        f32 heading = JMath::atanTable_.atan2_(ex, ey);
                        heading *= lbl_8053D398;
                        angle = (s32)heading;
                        angle += (s32)(4096.0f - 8192.0f * fn_80154744());
                    }
                }
            }
            *(f32*)(self + 0x2ac) = *(f32*)(self + 0x294) * JMath::sincosTable_.sinShort(angle);
            *(f32*)(self + 0x2b0) = *(f32*)(self + 0x294) * JMath::sincosTable_.cosShort(angle);
        }
        if ((dist < lbl_8053D3D8 && *(s32*)(self + 0x244) == 0) || *(s32*)(self + 0x240) == 0) {
            *(s32*)(self + 0x25c) = 0;
            *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
            *(s32*)(self + 0x238) = 8;
            *(s32*)(self + 0x230) = 6;
        }
        break;
    case 5:
        if (hit) {
            *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = 0.0f;
            *(u16*)(self + 0x234) = DirectionToAngle(*(u32*)(self + 0x98));
            *(s32*)(self + 0x248) = 0x28;
            if (*(s32*)(self + 0x26c) == 0) {
                if (fn_80154744() < 0.5f) {
                    *(u16*)(self + 0x234) -= 0x4000;
                } else {
                    *(u16*)(self + 0x234) += 0x4000;
                }
                *(s32*)(self + 0x26c) += 1;
            } else {
                *(s32*)(self + 0x26c) = 0;
                *(u16*)(self + 0x234) += 0x8000;
            }
        }
        if (*(s32*)(self + 0x248) == 0) {
            *(u16*)(self + 0x234) = angle + 0x8000;
            *(s32*)(self + 0x26c) = 0;
        }
        *(s32*)(self + 0x98) = ClassifyBamAngleToQuadrant(*(u16*)(self + 0x234));
        *(f32*)(self + 0x2ac) = 1.5f * JMath::sincosTable_.sinShort(*(u16*)(self + 0x234));
        *(f32*)(self + 0x2b0) = 1.5f * JMath::sincosTable_.cosShort(*(u16*)(self + 0x234));
        if (*(s32*)(self + 0x240) == 0) {
            *(s32*)(self + 0x238) = 20;
            *(s32*)(self + 0x23c) = (s32)(lbl_8053D3B4 * fn_80154744()) + 0x32;
            *(s32*)(self + 0x240) = (s32)((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744()) + 30;
            *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
            *(s32*)(self + 0x230) = 0;
        }
        break;
    case 9:
        if (dir >= 0) {
            *(s32*)(self + 0x98) = dir;
        }
        idx = *(s32*)(self + 0x280);
        if ((idx < 0 && (dist > lbl_8053D3AC || dir < 0)) || (idx >= 0 && *(s32*)(self + 0x288) == 1)) {
            *(s32*)(self + 0x230) = 0xb;
            break;
        }
        if (idx == -2) {
            ((Actor*)self)->v07();
            break;
        }
        *(s32*)(self + 0x23c) = 10;
    case 6:
        if (*(s32*)(self + 0x238) != 0) {
            *(s32*)(self + 0x274) = lbl_8049FF98[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)];
            break;
        }
        *(s32*)(self + 0x25c) += 1;
        *(s32*)(self + 0x25c) &= 3;
        *(s32*)(self + 0x238) = 8;
        switch (*(s32*)(self + 0x25c)) {
        case 0:
            *(s32*)(self + 0x238) = 0xf;
            if (*(s32*)(self + 0x23c) == 0) {
                *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x260) = 0;
                *(s32*)(self + 0x264) = 0;
                *(s32*)(self + 0x268) = 0;
                *(s32*)(self + 0x26c) = 0;
                *(s32*)(self + 0x270) = 0;
                *(s32*)(self + 0x238) = 20;
                *(s32*)(self + 0x23c) = (s32)(lbl_8053D3B4 * fn_80154744()) + 0x32;
                *(s32*)(self + 0x240) = (s32)((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744()) + 30;
                *(s32*)(self + 0x230) = 0;
            } else if (*(u32*)(self + 0x90) != 3) {
                *(s32*)(self + 0x238) = 8;
                *(s32*)(self + 0x244) = 10;
                *(s32*)(self + 0x240) = (s32)(70.0f * ((f32)(*(s32*)(self + 0x27c) & 7) * fn_80154744())) + 70;
                *(s32*)(self + 0x230) = 4;
                if (*(s32*)(self + 0x280) == -2) {
                    *(s32*)(self + 0x240) = (s32)(lbl_8053D3AC * fn_80154744()) + 150;
                    *(s32*)(self + 0x230) = 5;
                }
            }
            break;
        case 2:
            fn_801583E4(&pos.x, (f32*)(self + 0xc));
            switch (*(s32*)(self + 0x98)) {
            case 0:
                pos.x += lbl_8053D3D8;
                if (*(s32*)(self + 0x230) == 9) {
                    pos.y -= lbl_8053D3C0;
                } else {
                    pos.y -= lbl_8053D3DC;
                }
                break;
            case 1:
                pos.x -= lbl_8053D3D8;
                if (*(s32*)(self + 0x230) == 9) {
                    pos.y -= lbl_8053D3C0;
                } else {
                    pos.y -= lbl_8053D3DC;
                }
                break;
            case 2:
                pos.x -= lbl_8053D3D8;
                break;
            case 3:
                pos.x += lbl_8053D3D8;
                pos.y -= lbl_8053D3C0;
                break;
            }
            idx = Actor_CreateByID(GetActorPool(), 'OKTM', *(s32*)(self + 0x4), &pos, 1, -1, -1);
            if (idx >= 0) {
                o = (char*)ActorPool_GetByHandle(GetActorPool(), idx);
                Actor_PlaySound(self, 0x40085, 0);
                Actor_PlaySound(self, 0x4000d, 0);
                if (o != 0) {
                    switch (*(s32*)(self + 0x98)) {
                    case 0:
                        shotVel.x = lbl_8053D3E0;
                        shotVel.y = 0.0f;
                        shotVel.z = 0.0f;
                        break;
                    case 1:
                        shotVel.x = lbl_8053D3E4;
                        shotVel.y = 0.0f;
                        shotVel.z = 0.0f;
                        break;
                    case 2:
                        shotVel.x = 0.0f;
                        shotVel.y = lbl_8053D3E0;
                        shotVel.z = 0.0f;
                        break;
                    case 3:
                        shotVel.x = 0.0f;
                        shotVel.y = lbl_8053D3E4;
                        shotVel.z = 0.0f;
                        break;
                    }
                    *(s32*)(o + 0x98) = *(s32*)(self + 0x98);
                    *(JGeometry::TVec3<f32>*)(o + 0x3c) = shotVel;
                    *(s32*)(o + 0x23c) = 5;
                }
            }
            break;
        case 3:
            if (*(s32*)(self + 0x230) == 9) {
                *(s32*)(self + 0x270) += 1;
                if (*(s32*)(self + 0x270) >= 3) {
                    *(s32*)(self + 0x270) = 0;
                    *(s32*)(self + 0x238) = 0x32;
                }
            }
            break;
        }
        *(s32*)(self + 0x274) = lbl_8049FF98[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)];
        break;
    case 7:
        if (dist <= lbl_8053D3CC) {
            *(s32*)(self + 0x230) = 3;
        }
        break;
    case 8:
        if (*(s32*)(self + 0x248) == 1) {
            *(s32*)(self + 0x278) = 1;
        }
        idx = *(s32*)(self + 0x280);
        if (idx == -2) {
            ((Actor*)self)->v07();
            break;
        }
        if (dir < 0) {
            break;
        }
        if ((*(s32*)(self + 0x248) == 0 && dist < lbl_8053D3E8 && idx < 0) || (idx >= 0 && *(s32*)(self + 0x288) == 0)) {
            SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x358, 0, 1, 0, 0, 1, lbl_8053D3EC);
            *(s32*)(self + 0x278) = 0;
            *(u32*)(self + 0xb0) = 0x12202;
            Actor_PlaySound(self, 0x40067, 0);
            *(s32*)(self + 0x230) = 0xa;
        }
        break;
    case 0xa:
        ApproachClamped((f32*)(self + 0x298), 1.0f, 0.3f, 1.0f);
        if (*(f32*)(self + 0x298) > lbl_8053D3F0) {
            *(f32*)(self + 0x298) = 1.0f;
            *(s32*)(self + 0x270) = 0;
            *(s32*)(self + 0x230) = 9;
        }
        break;
    case 0xb:
        *(u32*)(self + 0xb0) = 0x4000000;
        ApproachClamped((f32*)(self + 0x298), 0.0f, 0.3f, 1.0f);
        if (*(f32*)(self + 0x298) < 0.1f) {
            SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x358, 0, 1, 0, 0, 1, lbl_8053D3EC);
            Actor_PlaySound(self, 0x40067, 0);
            *(f32*)(self + 0x298) = 0.1f;
            *(s32*)(self + 0x248) = 10;
            *(s32*)(self + 0x230) = 8;
        }
        break;
    case 0xc:
        *(f32*)(self + 0x2ac) = *(f32*)(self + 0x2b0) = *(f32*)(self + 0x2b4) = 0.0f;
        *(f32*)(self + 0x3c) = *(f32*)(self + 0x40) = *(f32*)(self + 0x44) = 0.0f;
        *(f32*)(self + 0x29c) = 0.0f;
        *(s32*)(self + 0x238) = 0;
        *(s32*)(self + 0x23c) = 30;
        *(u32*)(self + 0xb0) = 0x4000000;
        *(s32*)(self + 0x108) = 10000;
        *(s32*)(self + 0x230) = 0xd;
    case 0xd: {
        *(s32*)(self + 0xd8) = 0;
        *(s32*)(self + 0xdc) = 0;
        ApproachClamped((f32*)(self + 0xc), *(f32*)(self + 0x2b8), 0.1f, 0.5f);
        ApproachClamped((f32*)(self + 0x10), *(f32*)(self + 0x2bc), 0.1f, 0.5f);
        f32 dx = *(f32*)(self + 0xc) - *(f32*)(self + 0x2b8);
        f32 dy = *(f32*)(self + 0x10) - *(f32*)(self + 0x2bc);
        if (*(s32*)(self + 0x23c) == 0 && fn_80154378(dx * dx + dy * dy) < lbl_8053D3D8) {
            if (*(u32*)(self + 0x90) == 2) {
                if (*(s32*)(self + 0x274) != 0x14) {
                    Actor_PlaySound(self, 0x4001a, 0);
                    *(s32*)(self + 0x274) = 0x14;
                }
            } else {
                if (*(s32*)(self + 0x274) != 0x18) {
                    Actor_PlaySound(self, 0x4001a, 0);
                    *(s32*)(self + 0x274) = 0x18;
                }
            }
            *(f32*)(self + 0x29c) += 0.1f;
            if (fn_802DEB58() == 1) {
                if (*(f32*)(self + 0x29c) > 1.0f) {
                    SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x2a9, -1, 1, 0, 0, 1, 1.0f);
                    SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x2aa, -1, 0, 0, 0, 1, 1.0f);
                    Actor_PlaySound(self, 0x30047, 0);
                    ((Actor*)self)->detach();
                }
                return;
            } else {
                *(f32*)(self + 0x2a0) -= lbl_8053D3F8;
                if (*(f32*)(self + 0x2a0) < 0.1f) {
                    if (*(u8*)(self + 0x2a8) == 1) {
                        SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x2a9, -1, 1, 0, 0, 1, 1.0f);
                        SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 0x2aa, -1, 0, 0, 0, 1, 1.0f);
                        Actor_PlaySound(self, 0x5005f, 0);
                    }
                    ((Actor*)self)->detach();
                }
            }
        } else if (*(s32*)(self + 0x238) == 0 && *(u32*)(self + 0x90) != 2) {
            *(s32*)(self + 0x25c) += 1;
            *(s32*)(self + 0x25c) &= 3;
            *(s32*)(self + 0x238) = (s32)(0.5f * (f32)lbl_8049FEF8[*(s32*)(self + 0x25c)]);
            *(s32*)(self + 0x274) = lbl_8049FEB8[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)];
        }
        break;
    }
    case 0xe:
        *(s32*)(self + 0x230) = 0;
        n = ActorPool_ListOfTypeInRoom(GetActorPool(), 'SLR4', *(s32*)(self + 0x4), list, -1);
        for (i = 0; i < n; i++) {
            o = list[i];
            if (o != 0 && *(s32*)(self + 0x280) == *(s32*)(o + 0x28c)) {
                *(s32*)(self + 0x280) = *(s32*)(o + 0x198);
                *(s32*)(o + 0x290) += 1;
                if (*(u32*)(o + 0x90) == 1) {
                    *(s32*)(self + 0x28c) = 1;
                }
                if (*(u32*)(self + 0x90) == 2) {
                    *(s32*)(self + 0x230) = 0xf;
                } else if (*(u32*)(self + 0x90) == 3) {
                    *(s32*)(self + 0x230) = 8;
                }
                return;
            }
        }
        *(s32*)(self + 0x280) = -1;
        if (*(u32*)(self + 0x90) == 2) {
            *(s32*)(self + 0x230) = 0xf;
        } else if (*(u32*)(self + 0x90) == 3) {
            *(s32*)(self + 0x230) = 8;
        }
        break;
    case 0xf:
        if (*(s32*)(self + 0x260) == 0) {
            if (*(s32*)(self + 0x23c) == 0 && dir == lbl_8049FE78[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)] &&
                dist <= lbl_8053D3AC) {
                *(s32*)(self + 0x98) = dir;
                *(s32*)(self + 0x238) = 0xf;
                *(s32*)(self + 0x23c) = 0;
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x260) = 1;
            } else if (*(s32*)(self + 0x238) == 0) {
                *(s32*)(self + 0x238) = 0xf;
                *(s32*)(self + 0x274) = lbl_8049FE38[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)];
                *(s32*)(self + 0x25c) += 1;
                *(s32*)(self + 0x25c) &= 3;
                if (*(s32*)(self + 0x25c) == 0) {
                    *(s32*)(self + 0x98) ^= 2;
                    if (fn_80154744() < 0.5f) {
                        *(s32*)(self + 0x98) ^= 1;
                    }
                }
            }
        } else if (*(s32*)(self + 0x238) == 0) {
            *(s32*)(self + 0x238) = lbl_8049FE28[*(s32*)(self + 0x25c)];
            *(s32*)(self + 0x274) = lbl_8049FDE8[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)];
            if (*(s32*)(self + 0x25c) == 1) {
                fn_801583E4(&pos.x, (f32*)(self + 0xc));
                pos.x += lbl_8049FDA8[*(s32*)(self + 0x98) * 2];
                pos.z += lbl_8049FDA8[*(s32*)(self + 0x98) * 2 + 1];
                if (*(s32*)(self + 0x284) < 0) {
                    *(s32*)(self + 0x284) = Actor_CreateByID(GetActorPool(), 'HBMB', *(s32*)(self + 0x4), &pos, 6, -1, -1);
                    idx = *(s32*)(self + 0x284);
                    if (idx >= 0) {
                        o = (char*)ActorPool_GetByHandle(GetActorPool(), idx);
                        if (o != 0) {
                            *(s32*)(o + 0x98) = *(s32*)(self + 0x98);
                        }
                    }
                }
                *(s32*)(self + 0x238) += 10;
            }
            if (*(s32*)(self + 0x25c) == 2) {
                idx = *(s32*)(self + 0x284);
                if (idx >= 0) {
                    char* bomb = (char*)ActorPool_GetByHandle(GetActorPool(), idx);
                    f32 spd = lbl_8053D3FC + fn_80154744();
                    if (bomb != 0) {
                        if (*(s32*)(gGameSharedState + SHARED_STAGE) == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 3) {
                            s32 row = *(s32*)(self + 0x290) * 4;
                            bombVel.x = lbl_804A0008[row + *(s32*)(self + 0x98)][0];
                            if (lbl_8053D400 == bombVel.x) {
                                bombVel.x = spd;
                                if (*(s32*)(self + 0x98) == 1) {
                                    bombVel.x *= lbl_8053D404;
                                }
                            }
                            bombVel.y = lbl_804A0008[row + *(s32*)(self + 0x98)][1];
                            bombVel.z = lbl_8053D3E0;
                            *(JGeometry::TVec3<f32>*)(bomb + 0x3c) = bombVel;
                        } else {
                            switch (*(s32*)(self + 0x98)) {
                            case 0:
                                *(JGeometry::TVec3f*)(bomb + 0x3c) = OctorokBombVelocity(spd, 0.0f, lbl_8053D3E0);
                                break;
                            case 1:
                                *(JGeometry::TVec3f*)(bomb + 0x3c) = OctorokBombVelocity(-spd, 0.0f, lbl_8053D3E0);
                                break;
                            case 2:
                                *(JGeometry::TVec3f*)(bomb + 0x3c) = OctorokBombVelocity(0.0f, spd, lbl_8053D3E0);
                                break;
                            case 3:
                                *(JGeometry::TVec3f*)(bomb + 0x3c) = OctorokBombVelocity(0.0f, -spd, lbl_8053D3E0);
                                break;
                            }
                        }
                        Actor_PlaySound(self, 0x40086, 0);
                        Actor_PlaySound(self, 0x40008, 0);
                    }
                    *(s32*)(self + 0x258) = 20;
                    *(s32*)(self + 0x284) = -1;
                }
            }
            *(s32*)(self + 0x25c) += 1;
            if (*(s32*)(self + 0x25c) > 2) {
                *(s32*)(self + 0x25c) = 0;
                *(s32*)(self + 0x260) = 0;
                *(s32*)(self + 0x23c) = 0x5a;
            }
        }
        break;
    }
    if (*(s32*)(self + 0x238) > 0) {
        *(s32*)(self + 0x238) -= 1;
    }
    if (*(s32*)(self + 0x23c) > 0) {
        *(s32*)(self + 0x23c) -= 1;
    }
    if (*(s32*)(self + 0x240) > 0) {
        *(s32*)(self + 0x240) -= 1;
    }
    if (*(s32*)(self + 0x244) > 0) {
        *(s32*)(self + 0x244) -= 1;
    }
    if (*(s32*)(self + 0x248) > 0) {
        *(s32*)(self + 0x248) -= 1;
    }
    if (*(s32*)(self + 0x24c) > 0) {
        *(s32*)(self + 0x24c) -= 1;
    }
    if (*(s32*)(self + 0x250) > 0) {
        *(s32*)(self + 0x250) -= 1;
    }
    if (*(s32*)(self + 0x254) > 0) {
        *(s32*)(self + 0x254) -= 1;
    }
    if (*(s32*)(self + 0x258) > 0) {
        *(s32*)(self + 0x258) -= 1;
    }
    if (*(s32*)(self + 0x230) == 0xd) {
        return;
    }
    if (*(s32*)(self + 0x230) == 3 || *(s32*)(self + 0x230) == 4 || *(s32*)(self + 0x230) == 5) {
        if (!hit || *(s32*)(self + 0x230) != 5) {
            if (*(s32*)(self + 0x238) == 0) {
                *(s32*)(self + 0x25c) += 1;
                *(s32*)(self + 0x25c) &= 3;
                *(s32*)(self + 0x238) = (s32)(0.5f * (f32)lbl_8049FEF8[*(s32*)(self + 0x25c)]);
            }
            *(s32*)(self + 0x274) = lbl_8049FEB8[(*(s32*)(self + 0x98) << 2) + *(s32*)(self + 0x25c)];
        }
    }
    idx = *(s32*)(self + 0x280);
    if (idx >= 0) {
        o = (char*)ActorPool_GetByHandle(GetActorPool(), idx);
        if (o != 0) {
            if (*(s32*)(o + 0x288) == 0) {
                *(s32*)(self + 0x288) = 0;
            }
            if (*(s32*)(o + 0x288) == 1) {
                *(s32*)(self + 0x288) = 1;
                if (*(u32*)(self + 0x90) == 3 && *(s32*)(self + 0x230) == 9) {
                    *(s32*)(self + 0x230) = 0xb;
                }
            }
        } else {
            *(s32*)(self + 0x280) = -2;
            if (*(s32*)(self + 0x28c) == 1) {
                ((Actor*)self)->v07();
            }
        }
    }
}

extern "C" s32 fn_80157C68(char* self) {
    if (*(s32*)(self + 0x230) == 0xd) {
        return 1;
    }
    if (*(f32*)(self + 0x14) > lbl_8053D3D8) {
        return 0;
    }
    *(f32*)(self + 0x2b8) = *(f32*)(self + 0xc);
    *(f32*)(self + 0x2bc) = *(f32*)(self + 0x10);
    *(f32*)(self + 0x2c0) = *(f32*)(self + 0x14);
    *(f32*)(self + 0x2b8) = (f32)((s32)*(f32*)(self + 0x2b8) & 0xFFF8);
    *(f32*)(self + 0x2bc) = (f32)((s32)*(f32*)(self + 0x2bc) & 0xFFF8);
    s32 angle = (s16)DirectionToAngle(*(u32*)(self + 0x98));
    *(f32*)(self + 0x2b8) = lbl_8053D388 * JMath::sincosTable_.mTable[(u16)angle >> 5].first + *(f32*)(self + 0x2b8);
    angle = (s16)DirectionToAngle(*(u32*)(self + 0x98));
    *(f32*)(self + 0x2bc) = lbl_8053D388 * JMath::sincosTable_.mTable[(u16)angle >> 5].second + *(f32*)(self + 0x2bc);
    s32 k = (u16)getMapCellType(self + 0x2b8, *(s32*)(self + 4));
    if ((u32)(k - 2) <= 1 || k == 0xe) {
        if (k == 0xe && fn_802DE9A0() == 1) {
            *(u8*)(self + 0x2a8) = 1;
        }
        *(s32*)(self + 0xd8) = 0;
        *(s32*)(self + 0xdc) = 0;
        *(f32*)(self + 0x3c) = 0.0f;
        *(f32*)(self + 0x40) = 0.0f;
        *(f32*)(self + 0x44) = 0.0f;
        *(f32*)(self + 0x2ac) = 0.0f;
        *(f32*)(self + 0x2b0) = 0.0f;
        *(f32*)(self + 0x2b4) = 0.0f;
        *(s32*)(self + 0x254) = 10000;
        *(s32*)(self + 0x230) = 0xc;
        *(s32*)(self + 0x108) = 200;
        return 1;
    }
    return 0;
}

extern "C" void fn_80157E20(char* self) {
    s32 idx = *(s32*)(self + 0x284);
    if (idx >= 0) {
        void* p = ActorPool_GetByHandle(GetActorPool(), idx);
        if (p != NULL) {
            JGeometry::TVec3f v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 5.0f;
            *(JGeometry::TVec3f*)((char*)p + 0x3c) = v;
        }
        *(s32*)(self + 0x284) = -1;
    }
    if (*(s32*)(self + 0x108) <= 0) {
        s32 idx2 = *(s32*)(self + 0x280);
        if (idx2 >= 0) {
            void* p = ActorPool_GetByHandle(GetActorPool(), idx2);
            if (p != NULL) *(s32*)((char*)p + 0x290) -= 1;
        }
    }
}

extern "C" void* fn_80157ED0(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A00C8;
        char* p = (char*)this_;
        s32 idx = *(s32*)(p + 0x280);
        if (idx >= 0) {
            void* found = ActorPool_GetByHandle(GetActorPool(), idx);
            if (found != 0) *(s32*)((char*)found + 0x290) -= 1;
        }
        idx = *(s32*)(p + 0x284);
        if (idx >= 0) {
            void* found = ActorPool_GetByHandle(GetActorPool(), idx);
            if (found != 0) {
                JGeometry::TVec3f v;
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 5.0f;
                *(JGeometry::TVec3f*)((char*)found + 0x3c) = v;
            }
            *(s32*)(p + 0x284) = -1;
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) __dl__FPv(this_);
    }
    return this_;
}

// Initialize the enemy's movement, collision bounds, and starting state from its spawn parameters.
extern "C" void fn_80157FB0(Slr2* enemy) {
    GameContext* game;
    u32 directionBits;
    u32 speedBits;
    s32 spawnIndex;
    f32 randomFloat;
    enemy->field_60 = -8.0f;
    enemy->field_64 = -12.0f;
    enemy->field_68 = 8.0f;
    enemy->field_6C = 12.0f;
    enemy->field_7C.z = enemy->field_7C.y = -6.0f;
    enemy->field_8C = enemy->field_88 = 6.0f;
    enemy->field_70.y = enemy->field_70.x = -10.0f;
    enemy->field_7C.x = enemy->field_70.z = 10.0f;
    enemy->field_94 = (u16)((enemy->field_90 >> Slr2::MODE_SHIFT) & Slr2::SPAWN_VARIANT_MASK);
    enemy->mParentHandle = enemy->field_90 >> Slr2::PARENT_HANDLE_SHIFT;
    enemy->unk_0x28c = 0;
    if (enemy->mParentHandle == 0) {
        enemy->mParentHandle = -1;
    }
    for (s32 once = 0; once < 1; ++once) {
        enemy->unk_0x25c = 0;
        enemy->unk_0x260 = 0;
        enemy->unk_0x264 = 0;
        enemy->unk_0x268 = 0;
        enemy->unk_0x26c = 0;
        enemy->unk_0x270 = 0;
        enemy->unk_0x238 = 0;
        enemy->unk_0x23c = 0;
        enemy->unk_0x240 = 0;
        enemy->unk_0x244 = 0;
        enemy->unk_0x248 = 0;
        enemy->unk_0x24c = 0;
        enemy->unk_0x250 = 0;
        enemy->unk_0x254 = 0;
        enemy->unk_0x258 = 0;
        enemy->field_90 &= Slr2::SPAWN_VARIANT_MASK;
        enemy->mHealth = lbl_8049FDC8[enemy->field_90 * 2];
        enemy->unk_0x274 = 0;
        enemy->unk_0x278 = 0;
        enemy->unk_0x298 = 1.0f;
        enemy->mMoveVelocity.z = 0.0f;
        enemy->mMoveVelocity.y = 0.0f;
        enemy->mMoveVelocity.x = 0.0f;
        enemy->mVel.z = 0.0f;
        enemy->mVel.y = 0.0f;
        enemy->mVel.x = 0.0f;
        game = (GameContext*)gGameContext;
        game->rngSeed = game->rngSeed * 0x19660d + 0x3c6ef35f;
        randomFloat = *(f32*)&(directionBits = (game->rngSeed >> 9) | 0x3f800000);
        enemy->field_98 = (s32)(3.99f * (randomFloat - 1.0f)) & 3;
        enemy->unk_0x2a8 = 0;
        enemy->unk_0x238 = 8;
        enemy->mHeldActorHandle = -1;
        enemy->mSpawnSerial = lbl_8053AB50;
        enemy->unk_0x2aa = 0xffff;
        lbl_8053AB50++;
        enemy->mFlagsB0 = 0x12205;
        if (enemy->field_94 == 2 || enemy->field_90 == 3) {
            enemy->mFlagsB0 = 0x4000000;
        }
    }
    enemy->unk_0x290 = 0;
    if (enemy->field_90 == 2 && *(s32*)(gGameSharedState + SHARED_STAGE) == 0 && *(s32*)(gGameSharedState + SHARED_STAGE_PART) == 3) {
        enemy->mHealth = 1;
        for (spawnIndex = 0; spawnIndex < 6; spawnIndex++) {
            if ((s32)(0.1f * enemy->mPos.x) == lbl_8049FFD8[spawnIndex * 2] &&
                (s32)(0.1f * enemy->mPos.y) == lbl_8049FFD8[spawnIndex * 2 + 1]) {
                enemy->unk_0x290 = spawnIndex;
                break;
            }
        }
    }
    enemy->mMoveSpeed = 0.7f;
    if (enemy->field_94 == 1) {
        enemy->mMoveSpeed = 1.4f;
    }
    game = (GameContext*)gGameContext;
    game->rngSeed = game->rngSeed * 0x19660d + 0x3c6ef35f;
    randomFloat = *(f32*)&(speedBits = (game->rngSeed >> 9) | 0x3f800000);
    enemy->mChargeSpeed = 1.5f * enemy->mMoveSpeed + 0.2f * (randomFloat - 1.0f);
    enemy->unk_0x234 = 0;
    switch ((s32)enemy->field_90) {
    case 2:
        enemy->field_BC = 4;
        enemy->field_B8 = 1;
        enemy->mState = 0xf;
        break;
    case 1:
    default:
        enemy->field_BC = 2;
        enemy->field_B8 = 1;
        enemy->mState = 0;
        break;
    case 3:
        enemy->unk_0x298 = 0.0f;
        enemy->unk_0x278 = 1;
        enemy->mState = 8;
        break;
    }
    enemy->unk_0x29c = 0.0f;
    enemy->unk_0x2a0 = 1.0f;
    enemy->unk_0x288 = 0;
    if (enemy->mParentHandle >= 0) {
        enemy->mState = 0xe;
    }
}

extern "C" void fn_801583D4(void* thisObj, f32 x, f32 y, f32 z) {
	*(f32*)((char*)thisObj + 0x0) = x;
	*(f32*)((char*)thisObj + 0x4) = y;
	*(f32*)((char*)thisObj + 0x8) = z;
}

extern "C" void fn_801583E4(f32* dst, const f32* src) { dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; }

// MWCC generates the nine JAS pool constructors and destructor registrations from JASFakeMatchFSA.h.
void __sinit_tu_801555D8_cpp(void) {
}

