#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/Actor.h"
#include "JSystem/JMath/Inline.h"
#include "Game/ItemBase.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"

struct OktmVec3 {
    f32 x;
    f32 y;
    f32 z;

    OktmVec3& operator+=(const OktmVec3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

extern "C" void* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* entry, s32 a, void* b, s32 d, s32 e);
extern "C" u16 getMapCellType(void* a, s32 b);
extern "C" u16 getMapTileId(void* a, s32 b);
extern "C" void* GetAreaManager(void);

extern "C" char lbl_8049F5D8[];
extern "C" void __dt__5ActorFv(Actor*, s32);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" u8 fn_801F2A10(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 flag);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 DirectionToAngle(s32 angle);
extern "C" void Actor_Spawn(void* mgr, u32 id, s32 room, void* pos, s32 flag);
extern "C" void SpawnParticleEffect(s32 room, void* pos, f32 scale, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" s32 ClassifyBamAngleToQuadrant(s32 angle);
extern "C" s32 lbl_8049F548[];
extern "C" s32 lbl_8049F558[];
extern "C" f32 sincosTable___5JMath[];
#include "JSystem/JMath/JMath.h"

struct Tmp16 {
    u32 x;
    u32 y;
    s32 a;
    s32 b;
};

class ResMgr {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* vf18(u32 type, const char* name);
};

class ResMgrFsa {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void* vf18(u32 type, const char* name);
};

extern "C" Actor* fn_80146BC8(Actor* p, s16 n) {
    if (p) {
        *(void**)p = lbl_8049F5D8;
        __dt__5ActorFv(p, 0);
        if (n > 0) {
            operator delete(p);
        }
    }
    return p;
}

extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Actor_DrawSpriteShadow(const char* name, s32 id, Vec* pos, DrawRec* rec);
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, f32 sx, f32 sy, DrawRec* rec);
extern const char lbl_80465BD8[];
extern const char lbl_80465BEC[];
extern u8* gGameContext;
extern u8* gGraphicsMgr;
#pragma opt_propagation off
// OKTM draw: draws the projectile's sprite for its kind (spawn param at +0x90), faded by the
// alpha at +0x248 and animated by the frame at +0x24C. Kind 0 on the GBA screens (room 8) also
// draws a shadow offset by the camera scroll; kinds 1/5 draw a 'SOB ' sprite on the TV only.
extern "C" void Oktm_Draw(char* this_) {
    DrawRec rec;
    Tmp16 scroll;
    Vec pos;

    *(u8*)((u8*)&rec + 0x13) = *(s32*)(this_ + 0x248); // low byte of rec.w10: alpha
    switch (*(s32*)(this_ + 0x90)) {
    case 0:
        if (*(s32*)(this_ + 0x4) == 8) {
            void* camera = GetAreaManager();
            Tmp16* scrollPtr = &scroll;
            *scrollPtr = *(Tmp16*)((u8*)camera + 0xcc);
            Vec* actorPos = (Vec*)(this_ + 0xc);
            pos.x = actorPos->x;
            pos.y = actorPos->y;
            pos.z = actorPos->z;
            pos.x += *(f32*)&scrollPtr->x;
            pos.y += *(f32*)&scrollPtr->y;
            Actor_DrawSpriteShadow(lbl_80465BD8, 0x25, &pos, &rec);
            Actor_DrawSobSprite(this_, lbl_80465BEC, 0x317, &rec, 1, 0, 0, 1.0f, 1.0f);
        } else {
            Actor_DrawSobSprite(this_, lbl_80465BD8, 0x25, &rec, 1, 0, 0, 1.0f, 1.0f);
        }
        break;
    case 4:
        rec.w30 = 0x11;
        Actor_DrawSprite(this_, lbl_80465BD8, *(s32*)(this_ + 0x24c) + 0xe5, &rec, -1, 1.0f, 1.0f);
        break;
    case 1:
    case 5: {
        s32 spriteId = *(s32*)(this_ + 0x24c) + 0x4c;
        if (*(s32*)(this_ + 0x4) < 8) {
            void* sprites = ((ResMgrFsa*)(*(ResMgr**)(gGameContext + GAME_UI_ARCHIVE)))->vf18('SOB ', lbl_80465BEC);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), this_ + 0xc, sprites, spriteId, 1.0f, 1.0f, &rec);
        }
        break;
    }
    case 2:
        Actor_DrawSobSprite(this_, lbl_80465BEC, *(s32*)(this_ + 0x24c) + 0x170, &rec, 7, 0, 0, 1.0f, 1.0f);
        break;
    case 3:
        Actor_DrawSobSprite(this_, lbl_80465BEC, 0x1ba, 0, 0, 0, 0, 1.0f, 1.0f);
        break;
    }
}
#pragma opt_propagation reset
extern const f32 lbl_8053D094;
extern "C" void fn_80146F58(char* this_) {
    s32 r30;
    u8 r29 = 0;
    JMathInlineVEC::PSVECAdd((Vec*)(this_ + 0xc), (Vec*)(this_ + 0x3c), (Vec*)(this_ + 0xc));
    r30 = *(s32*)(this_ + 0x98);
    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (*(s32*)(this_ + 0x23c) == 0) {
            if (*(s32*)(this_ + 0x90) == 5) {
                *(u8*)(this_ + 0x11c) = 0;
                break;
            }
            r29 = Actor_ResolveTerrainCollision(this_, 0, 0);
        }
        if (*(u32*)(this_ + 0x90) == 2 || *(u32*)(this_ + 0x90) == 3) {
            r30 = -1;
        }
        if (fn_801F2A10(this_, -1, r30, 1, 1)) {
            *(s32*)(this_ + 0x230) = 1;
            break;
        }
        if (r29 == 0 && !Actor_HitOverlappingPlayers(this_, *(s32*)(this_ + 0x114), -1, 1)) {
            break;
        }
        if (*(s32*)(this_ + 0x90) == 1 || *(s32*)(this_ + 0x90) == 5) {
            if (r29 != 0) goto bounce;
        }
        if (r29 == 0) {
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x24a, 0, 1, 0, 0, 1);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x24b, 0, 1, 0, 0, 1);
        } else {
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x339, 0, 1, 0, 0, 1);
        }
        *(u8*)(this_ + 0x11c) = 0;
        break;
bounce:
            Actor_PlaySound(this_, 0x30000, 0);
            *(f32*)(this_ + 0x3c) = 0.0f;
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
            *(s32*)(this_ + 0x240) = 0;
            *(s32*)(this_ + 0x234) = 0;
            *(s32*)(this_ + 0x230) = 3;
        break;
    case 1:
        Actor_PlaySound(this_, 0x400D1, 0);
        if (*(u32*)(this_ + 0x90) == 1) {
            *(s32*)(this_ + 0x238) = 100;
            switch (*(s32*)(this_ + 0x98)) {
            case 0:
                *(s32*)(this_ + 0x240) = 3;
                break;
            case 1:
                *(s32*)(this_ + 0x240) = 1;
                break;
            case 2:
                *(s32*)(this_ + 0x240) = 0;
                break;
            case 3:
                *(s32*)(this_ + 0x240) = 2;
                break;
            }
            *(f32*)(this_ + 0x3c) *= -0.7f;
            *(f32*)(this_ + 0x40) *= -0.7f;
            *(f32*)(this_ + 0x44) = 5.0f;
        } else {
            *(f32*)(this_ + 0x3c) *= -0.3f;
            *(f32*)(this_ + 0x40) *= -0.3f;
            *(f32*)(this_ + 0x44) = 3.0f;
        }
        *(s32*)(this_ + 0x108) = 0;
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x117, 0, 1, 0, 0, 1);
        SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x118, 0, 1, 0, 0, 1);
        *(s32*)(this_ + 0x230) = 2;
        break;
    case 2:
        if (*(u32*)(this_ + 0x90) == 1 && (*(s32*)(this_ + 0x238) & 1) == 0) {
            *(s32*)(this_ + 0x240) += 1;
            *(s32*)(this_ + 0x240) &= 3;
            *(s32*)(this_ + 0x98) = lbl_8049F548[*(s32*)(this_ + 0x240)];
        }
        *(s32*)(this_ + 0x248) -= 10;
        if (*(s32*)(this_ + 0x248) < 0) {
            *(s32*)(this_ + 0x248) = 0;
        }
        *(f32*)(this_ + 0x44) -= 0.3f;
        if (*(f32*)(this_ + 0x14) < 0.0f) {
            *(u8*)(this_ + 0x11c) = 0;
        }
        break;
    case 3:
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = 1;
            *(s32*)(this_ + 0x240) += 1;
            if (*(s32*)(this_ + 0x240) == 6) {
                *(s32*)(this_ + 0x234) = 30;
            } else if (*(s32*)(this_ + 0x240) >= 7) {
                *(u8*)(this_ + 0x11c) = 0;
            }
        }
        break;
    case 4:
    case 5:
    case 6: {
        char* tgt;
        *(s32*)(this_ + 0xb0) = 0;
        r30 = *(s32*)(this_ + 0x258);
        if (r30 >= 0) {
            tgt = (char*)ActorPool_GetByHandle(GetActorPool(), r30);
            if (tgt != 0) {
                s32 i = ((u16)(DirectionToAngle(*(s32*)(tgt + 0x98)) - *(u16*)(this_ + 0x25c)) >> 5) * 2;
                f32 dx;
                f32 dy;
                *(f32*)(this_ + 0xc) = *(f32*)(this_ + 0x254) * sincosTable___5JMath[i];
                i = ((u16)(DirectionToAngle(*(s32*)(tgt + 0x98)) - *(u16*)(this_ + 0x25c)) >> 5) * 2;
                *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x254) * sincosTable___5JMath[i + 1];
                *(f32*)(this_ + 0xc) += *(f32*)(tgt + 0xc);
                *(f32*)(this_ + 0x10) += *(f32*)(tgt + 0x10);
                *(f32*)(this_ + 0x14) = *(f32*)(tgt + 0x14);
                dx = *(f32*)(this_ + 0xc) - *(f32*)(tgt + 0xc);
                dy = *(f32*)(this_ + 0x10) - *(f32*)(tgt + 0x10);
                f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
                angle *= lbl_8053D094;
                *(s32*)(this_ + 0x98) = ClassifyBamAngleToQuadrant((u16)(s32)angle);
                if (*(s32*)(this_ + 0x240) < 6) {
                    *(s32*)(this_ + 0x240) += 1;
                } else if (*(s32*)(this_ + 0x230) == 6) {
                    *(s32*)(this_ + 0x244) += 1;
                    if (*(s32*)(this_ + 0x244) > 20) {
                        *(u8*)(this_ + 0x11c) = 0;
                    }
                }
                break;
            }
        }
        if (*(s32*)(this_ + 0x230) == 4) {
            Actor_Spawn(GetActorPool(), 0x52555059, *(s32*)(this_ + 4), this_ + 0xc, 1);
        }
        *(u8*)(this_ + 0x11c) = 0;
        break;
    }
    }
    for (int i = 0; i < 3; ++i) {
        char* timerBase = this_ + i * 4;
        s32* timer = (s32*)(timerBase + 0x234);
        if (*timer > 0) {
            --*timer;
            if (*(s32*)(this_ + 0x230) == 0 && *(s32*)(this_ + 0x234) == 0) {
                *(u8*)(this_ + 0x11c) = 0;
            }
        }
    }
    switch (*(s32*)(this_ + 0x90)) {
    case 2:
    case 4:
        if (*(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x238) = 3;
            *(s32*)(this_ + 0x24c) += 1;
            *(s32*)(this_ + 0x24c) &= 3;
        }
        break;
    case 1:
    case 5:
        if (*(s32*)(this_ + 0x230) == 0 || *(s32*)(this_ + 0x230) == 2) {
            *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x98);
        } else {
            s32 frame;
            s32 direction;
            direction = *(s32*)(this_ + 0x98);
            frame = *(s32*)(this_ + 0x240);
            direction *= 8;
            s32 index = direction + frame;
            *(s32*)(this_ + 0x24c) = lbl_8049F558[index];
        }
        break;
    case 3:
    default:
        break;
    }
}

extern "C" u32 fn_80147620(Actor* a, s32 b, void* c) {
    s32 region = a->field_198;
    void* base = fn_8020D58C();
    u8 idx = static_cast<u8*>(base)[1];
    if (fn_8020D6AC(static_cast<u8*>(base) + idx * 0x784 + 4, b, c, region, 0) != 0) {
        return 1;
    }
    s32 kind = getMapCellType(c, b);
    s32 sub = getMapTileId(c, b);
    if (sub == 0x230 || sub == 0x231) {
        return 0;
    }
    if (kind != 0x0 && kind != 0x4 && kind != 0x5 && kind != 0x6 && kind != 0x7 && kind != 0x2 && kind != 0x3 &&
        kind != 0x50 && kind != 0xe && kind != 0xc && kind != 0x27 && kind != 0x28 && kind != 0x29 &&
        kind != 0x2a && kind != 0x2b && kind != 0x2c && kind != 0x2d && kind != 0x2e && kind != 0x2f &&
        kind != 0x20 && kind != 0xd && kind != 0x39 && kind != 0x3a && kind != 0x3b && kind != 0x4c &&
        kind != 0x4d && kind != 0x4e && kind != 0x4f && kind != 0x24) {
        if (sub == 0x3a || sub == 0x3d) {
            return 0;
        }
        if (kind == 0x25) {
            return static_cast<u8*>(GetAreaManager())[0x171] == 0;
        }
        if (kind == 0x26) {
            return static_cast<u8*>(GetAreaManager())[0x171] == 1;
        }
        if (kind != 0x22 || static_cast<u8*>(GetAreaManager())[0x170] == 1) {
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_80147834(char* this_) {
    *(f32*)(this_ + 0x60) = -2.0f;
    *(f32*)(this_ + 0x64) = -2.0f;
    *(f32*)(this_ + 0x68) = 2.0f;
    *(f32*)(this_ + 0x6c) = 2.0f;
    *(f32*)(this_ + 0x80) = -2.0f;
    *(f32*)(this_ + 0x84) = -2.0f;
    *(f32*)(this_ + 0x88) = 2.0f;
    *(f32*)(this_ + 0x8c) = 2.0f;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x250) = 0;
    *(s32*)(this_ + 0x234) = 300;
    *(s32*)(this_ + 0x98) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(u32*)(this_ + 0x248) = 0xff;
    if (*(s32*)(this_ + 0x90) == 3) {
        *(f32*)(this_ + 0x60) = -6.0f;
        *(f32*)(this_ + 0x64) = -6.0f;
        *(f32*)(this_ + 0x68) = 6.0f;
        *(f32*)(this_ + 0x6c) = 6.0f;
        *(f32*)(this_ + 0x80) = -6.0f;
        *(f32*)(this_ + 0x84) = -6.0f;
        *(f32*)(this_ + 0x88) = 6.0f;
        *(f32*)(this_ + 0x8c) = 6.0f;
    }
    switch (*(s32*)(this_ + 0x90)) {
    case 5:
        *(s32*)(this_ + 0x234) = 10000;
        *(s32*)(this_ + 0x23c) = 300;
    case 1:
        *(s32*)(this_ + 0xb0) = 6;
        break;
    case 2:
        *(s32*)(this_ + 0x238) = 3;
        *(f32*)(this_ + 0x14) = 8.0f;
        *(s32*)(this_ + 0xb0) = 7;
        break;
    }
    *(s32*)(this_ + 0x230) = 0;
}

// MWCC initializes the nine shared JAS pools once and registers their destructors.
void __sinit_OKTM_80146BC8_cpp(void) {
}

