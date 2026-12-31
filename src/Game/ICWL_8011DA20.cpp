#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JKernel/JKRArchive.h"
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, DrawRec* rec, f32 sx, f32 sy);
extern "C" void Actor_DrawSobSprite(void* a, const char* name, s32 id, DrawRec* rec, s32 p5, s32 p6, s32 p7, f32 f6, f32 f7);
extern void* gGameContext;
extern void* gGraphicsMgr;
extern char lbl_80464C30[];
extern char lbl_80464C44[];
extern const f32 lbl_8053C8C4;
extern const f32 lbl_8053C8C8;
extern const f32 lbl_8053C8CC;
extern const f32 lbl_8053C8D0;

extern "C" void __ct__5ActorFv(void* this_);
extern "C" void fn_801D267C(void* anim);
extern void* lbl_8049DE18[];
extern const f32 lbl_8053C8BC;
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_8049CC34[];
extern "C" void v01__5ActorFv(void* this_);
extern "C" void AnmSeqCtrl_SetSequenceTable(void*, void*, s32);
extern "C" void AnmSeqCtrl_SetSeq(void*, s32, s32, s32);
extern "C" void AnmSeqCtrl_SetFrame(void*, f32);
extern u8 lbl_80539F28[8];
extern const f32 lbl_8053C8B8;
extern const f32 lbl_8053C8C0;
extern const f32 lbl_8053C8DC;
extern const f32 lbl_8053C8E0;
extern const f32 lbl_8053C8E4;
extern const f32 lbl_8053C8E8;
extern const f32 lbl_8053C8EC;
extern const f32 lbl_8053C8F0;
extern const f32 lbl_8053C8D4;
extern const f32 lbl_8053C8D8;
extern const f32 lbl_8053C8BC;
extern u32 lbl_80464C0C[];
extern u32 lbl_80464BE8[];
extern "C" void v03__5ActorFv(void* this_);
extern "C" void detach__5ActorFv(void* this_);
extern "C" void Players_RegisterArea(void* box, u32 a, u32 b);
extern "C" s32 fn_8023AA18(void* box, s32 room, void* vec = 0);
extern "C" s32 fn_8023AB94(void* box, s32 room, void* vec);
extern "C" s32 FindPlayerTouchingBox(void* box, s32 room, void* vec);
extern "C" s32 FindPlayerPcdmTouchingBox(void* box, s32 room, void* vec);
extern "C" s32 FindPlayerArrowTouchingBox(void* box, s32 room, void* vec);
extern "C" void Player_HitGroupFromPosition(s32 idx, void* vec);
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, void* a, void* b, u32 c, s32 d);
extern "C" void Actor_PlaySound(void* this_, u32 code, u32 z);
extern "C" void Actor_PlayJingle(void* this_, s32 p);
extern "C" s32 fn_801F2718(void* this_, u32 code);
extern "C" void* GetActorPool(void);
extern "C" void Actor_CreateByID(void* mgr, u32 name, u32 room, void* pos, u32 arg, s32 a, s32 b);
extern "C" void Slk2_GetArrowVelocity(s32 idx, s32 a);
extern "C" void Slk2_ResolveBoomerangHit(s32 idx, void* a, void* b, s32 c);
extern "C" void Slk2_ConsumePcdmHit(s32 idx, s32 a, s32 b);
extern "C" void* GetParticleSystem(void);
extern "C" void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* mgr, void* emitter);
extern "C" void* fn_8020D58C(void);
extern "C" void fn_8020D7D0(void* entry, u32 handle);
extern "C" s32 ApproachByStep(void* value, f32 target, f32 step);
extern "C" s32 SpawnParticleEffect(u32 room, void* pos, f32 scale, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern "C" void fn_801D1C18(void* p);
extern "C" void v06__5ActorFv(void* this_);
struct ICWLVec2 {
    ICWLVec2() {}
    ICWLVec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    f32 x, y;
};

struct ICWLResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* vf18(u32 type, const char* name);
};

struct ICWLPos {
    f32 x, y, z;
};

struct ICWLBox {
    f32 x0, y0, x1, y1;
    void offset(f32 x, f32 y) {
        x0 += x;
        y0 += y;
        x1 += x;
        y1 += y;
    }
};

static inline void icwlDrawSprite(void* pos, const char* name, s32 id, DrawRec* rec) {
    void* res = (*(JKRArchive**)((u8*)gGameContext + GAME_UI_ARCHIVE))->getResource(0x534f4220, name);
    Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), pos, res, id, rec, lbl_8053C8BC, lbl_8053C8BC);
}

extern int __float_epsilon[];
// Draw the wall's two sprite layers and its type-specific overlay.
extern "C" void fn_8011DA20(u8* wall) {
    v06__5ActorFv(wall);
    DrawRec wallDraw;
    DrawRec overlayDraw;
    f32 scaleMatrix[3][4];
    JGeometry::TVec3<f32> overlayPosition;
    if (!(((JGeometry::TVec3<f32>*)(wall + 0x54))->squared() <= lbl_8053C8C4 * (*(f32*)__float_epsilon))) {
        scaleMatrix[0][3] = lbl_8053C8B8;
        scaleMatrix[1][3] = lbl_8053C8B8;
        scaleMatrix[2][3] = lbl_8053C8B8;
        f32 scaleY = *(f32*)(wall + 0x58);
        f32 scaleX = *(f32*)(wall + 0x54);
        f32 scaleZ = *(f32*)(wall + 0x5c);
        scaleMatrix[0][0] = scaleX;
        scaleMatrix[0][1] = lbl_8053C8B8;
        scaleMatrix[0][2] = lbl_8053C8B8;
        scaleMatrix[1][0] = lbl_8053C8B8;
        scaleMatrix[1][1] = scaleY;
        scaleMatrix[1][2] = lbl_8053C8B8;
        scaleMatrix[2][0] = lbl_8053C8B8;
        scaleMatrix[2][1] = lbl_8053C8B8;
        scaleMatrix[2][2] = scaleZ;
        wallDraw.w18 = scaleMatrix;
    }
    if ((*(s32*)(wall + 0x230) == 0 && *(f32*)(wall + 0x54) >= lbl_8053C8C8) || (*(s32*)(wall + 0x230) == 1 && *(f32*)(wall + 0x54) >= lbl_8053C8CC)) {
        JGeometry::TVec3<f32>* worldPosition = (JGeometry::TVec3<f32>*)(wall + 0xc);
        overlayPosition = *worldPosition;
        switch (*(s32*)(wall + 0x23c)) {
        case 0: case 7: break;
        case 1:
            if (*(s32*)(wall + 0x4) < 8) {
                icwlDrawSprite(worldPosition, lbl_80464C30, 0xe9, 0);
            }
            break;
        case 2:
            if (*(s32*)(wall + 0x4) < 8) {
                icwlDrawSprite(worldPosition, lbl_80464C44, 0x11, 0);
            }
            break;
        case 3:
            overlayDraw.ids[2] = 4;
            if (*(s32*)(wall + 0x4) < 8) {
                icwlDrawSprite(worldPosition, lbl_80464C44, 0x200, &overlayDraw);
            }
            break;
        case 4:
            overlayDraw.b1d = -1;
            overlayPosition.y += lbl_8053C8D0;
            if (*(s32*)(wall + 0x4) < 8) {
                icwlDrawSprite(&overlayPosition, lbl_80464C30, 0x14c, &overlayDraw);
            }
            break;
        case 5:
            if (*(s32*)(wall + 0x4) < 8) {
                icwlDrawSprite(&overlayPosition, lbl_80464C44, 0x5e, &overlayDraw);
            }
            break;
        case 6:
            if (*(s32*)(wall + 0x4) < 8) {
                icwlDrawSprite(&overlayPosition, lbl_80464C44, 0x31, &overlayDraw);
            }
            break;
        case 8:
            if (*(s32*)(wall + 0x4) < 8) {
                icwlDrawSprite(&overlayPosition, lbl_80464C44, 0x2c, &overlayDraw);
            }
            break;
        }
        }
    Actor_DrawSobSprite(wall, lbl_80464C44, *(s32*)(wall + 0x254) + 0x1ca, &wallDraw, 7, 0, 0, lbl_8053C8BC, lbl_8053C8BC);
    if (*(s32*)(wall + 0x230) == 0) {
        wallDraw.b1c = 1;
    }
    Actor_DrawSobSprite(wall, lbl_80464C44, *(s32*)(wall + 0x254) + 0x1cb, &wallDraw, 7, 0, 0, lbl_8053C8BC, lbl_8053C8BC);
}

static inline void icwlGetBox(u8* this_, ICWLBox* box) {
    *box = *(ICWLBox*)(this_ + 0x60);
    box->x0 += *(f32*)(this_ + 0xc);
    box->y0 += *(f32*)(this_ + 0x10);
    box->x1 += *(f32*)(this_ + 0xc);
    box->y1 += *(f32*)(this_ + 0x10);
}

static inline void icwlGetBox2(u8* this_, ICWLBox* box, f32 x, f32 y) {
    *box = *(ICWLBox*)(this_ + 0x70);
    box->x0 += x;
    box->y0 += y;
    box->x1 += x;
    box->y1 += y;
}

static inline void icwlKillEmitter(void** emitter) {
    if (*(u32*)emitter != 0) {
        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)GetParticleSystem() + 0xc), *emitter);
        *emitter = 0;
    }
}

static inline void icwlRelease(u32 handle) {
    u8* base = (u8*)fn_8020D58C();
    fn_8020D7D0(base + 4 + base[0] * 0x784, handle);
}

static inline bool icwlHitPlayer(u8* this_) {
    s32 idx = Actor_FindOverlappingPlayer(this_, 0, 0, 1, -1);
    if (idx >= 0) {
        Actor_PlaySound(this_, 0x400D1, 0);
        ICWLVec2 v(((f32*)(this_ + 0xc))[0], ((f32*)(this_ + 0xc))[1]);
        Player_HitGroupFromPosition(idx, &v);
        return true;
    }
    return false;
}

static inline bool icwlHitObject(u8* this_) {
    ICWLVec2 v;
    ICWLBox box;
    f32 out[3];
    s32 idx;
    v.x = lbl_8053C8B8;
    v.y = lbl_8053C8B8;
    icwlGetBox2(this_, &box, *(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10) - *(f32*)(this_ + 0x14));
    if (fn_8023AA18(&box, *(s32*)(this_ + 0x4), &v) >= 0) {
        return true;
    }
    idx = FindPlayerArrowTouchingBox(&box, *(s32*)(this_ + 0x4), &v);
    if (idx >= 0) {
        Slk2_GetArrowVelocity(idx, 0);
        return true;
    }
    idx = FindPlayerTouchingBox(&box, *(s32*)(this_ + 0x4), &v);
    if (idx >= 0) {
        Slk2_ResolveBoomerangHit(idx, &v, out, 0);
        return true;
    }
    idx = FindPlayerPcdmTouchingBox(&box, *(s32*)(this_ + 0x4), &v);
    if (idx >= 0) {
        Slk2_ConsumePcdmHit(idx, 0, 0);
        return true;
    }
    return false;
}

static inline bool icwlHitFire(u8* this_) {
    ICWLBox box;
    ICWLVec2 v;
    icwlGetBox(this_, &box);
    v.y = v.x = lbl_8053C8B8;
    if (fn_8023AB94(&box, *(s32*)(this_ + 0x4), &v) >= 0 || fn_801F2718(this_, 0x46495245) >= 0) {
        return true;
    }
    return false;
}

// Checks the ice wall for impacts, then shrinks it after a fire hit and spawns its configured actor.
extern "C" void fn_8011E030(u8* iceWall) {
    ICWLBox bounds;
    u32 spawnActorId;
    u32 spawnParam;

    v03__5ActorFv(iceWall);
    icwlGetBox(iceWall, &bounds);

    enum IceWallState { Intact, Melting, Melted };
    switch (*(s32*)(iceWall + 0x234)) {
    case Intact:
        Players_RegisterArea(&bounds, *(s32*)(iceWall + 0x4), *(u32*)(iceWall + 0x198));
        if (icwlHitPlayer(iceWall)) {
            break;
        }
        if (icwlHitObject(iceWall)) {
            break;
        }
        if (icwlHitFire(iceWall)) {
            icwlKillEmitter((void**)(iceWall + 0x100));
            icwlKillEmitter((void**)(iceWall + 0x104));
            s32 room = *(s32*)(iceWall + 0x4);
            if (room == 0) {
                f32 scale = lbl_8053C8BC;
                if (*(s32*)(iceWall + 0x230) == 1) {
                    scale = lbl_8053C8C0;
                }
                *(void**)(iceWall + 0x27C) = (void*)SpawnParticleEffect(room, iceWall + 0xc, scale, 0x28D, 1, 0, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(iceWall + 0x4), iceWall + 0xc, scale, 0x28E, 1, 0, 0, 0, 1);
            }
            Actor_PlaySound(iceWall, 0x30061, 0);
            *(s32*)(iceWall + 0x234) = Melting;
        } else {
            u32 actorHandle = *(u32*)(iceWall + 0x198);
            u8* hitRectManager = (u8*)fn_8020D58C();
            fn_8020D7D0(hitRectManager + 4 + hitRectManager[0] * 0x784, actorHandle);
        }
        break;
    case Melting:
        if (ApproachByStep(iceWall + 0x240, lbl_8053C8D4, lbl_8053C8D8) == 0) {
            u8* emitter = *(u8**)(iceWall + 0x27C);
            if (emitter != 0) {
                *(u32*)(emitter + 0xF4) |= 1;
                *(s32*)(emitter + 0x24) = 1;
            }
            switch (*(s32*)(iceWall + 0x238)) {
            case 0:
                break;
            case 1:
                Actor_PlayJingle(iceWall, 3);
                break;
            case 2:
                Actor_PlayJingle(iceWall, 0x42);
                break;
            case 3:
                Actor_PlayJingle(iceWall, 6);
                break;
            }
            if (*(s32*)(iceWall + 0x23C) != 0) {
                spawnParam = lbl_80464C0C[*(s32*)(iceWall + 0x23C)];
                spawnActorId = lbl_80464BE8[*(s32*)(iceWall + 0x23C)];
                Actor_CreateByID(GetActorPool(), spawnActorId, *(s32*)(iceWall + 0x4), iceWall + 0xc, spawnParam, -1, -1);
            }
            detach__5ActorFv(iceWall);
            *(s32*)(iceWall + 0x234) = Melted;
        }
        break;
    case Melted:
        break;
    }
    f32 wallScale = *(f32*)(iceWall + 0x240);
    *(f32*)(iceWall + 0x54) = wallScale;
    *(f32*)(iceWall + 0x58) = wallScale;
    *(f32*)(iceWall + 0x5C) = wallScale;
    fn_801D1C18(iceWall + 0x244);
}

extern "C" void fn_8011E4FC(u8* this_) {
    v01__5ActorFv(this_);
    *(s32*)(this_ + 0x230) = *(s32*)(this_ + 0x90) & 0xF;
    *(s32*)(this_ + 0x238) = (*(s32*)(this_ + 0x90) >> 4) & 0xF;
    *(s32*)(this_ + 0x23C) = (*(s32*)(this_ + 0x90) >> 8) & 0xFF;
    switch (*(s32*)(this_ + 0x230)) {
    case 1: {
        f32 f0 = lbl_8053C8C0;
        f32 f1 = lbl_8053C8E4;
        f32 f2 = lbl_8053C8E0;
        f32 f3 = lbl_8053C8DC;
        *(f32*)(this_ + 0x240) = f0;
        f32 f4 = *(f32*)(this_ + 0x240);
        *(f32*)(this_ + 0x54) = f4;
        *(f32*)(this_ + 0x58) = f4;
        *(f32*)(this_ + 0x5C) = f4;
        *(f32*)(this_ + 0x60) = f3;
        *(f32*)(this_ + 0x64) = f3;
        *(f32*)(this_ + 0x68) = f2;
        *(f32*)(this_ + 0x6C) = f2;
        *(f32*)(this_ + 0x80) = f1;
        *(f32*)(this_ + 0x84) = f1;
        f0 = lbl_8053C8E8;
        *(f32*)(this_ + 0x88) = f0;
        *(f32*)(this_ + 0x8C) = f0;
        break;
    }
    case 0:
    default: {
        f32 f0 = lbl_8053C8EC;
        f32 f1 = lbl_8053C8DC;
        f32 f2 = lbl_8053C8F0;
        *(f32*)(this_ + 0x60) = f0;
        *(f32*)(this_ + 0x64) = f0;
        f0 = lbl_8053C8E0;
        *(f32*)(this_ + 0x68) = f2;
        *(f32*)(this_ + 0x6C) = f2;
        *(f32*)(this_ + 0x80) = f1;
        *(f32*)(this_ + 0x84) = f1;
        *(f32*)(this_ + 0x88) = f0;
        *(f32*)(this_ + 0x8C) = f0;
        break;
    }
    }
    *(f32*)(this_ + 0x70) = *(f32*)(this_ + 0x60);
    *(f32*)(this_ + 0x74) = *(f32*)(this_ + 0x64);
    *(f32*)(this_ + 0x78) = *(f32*)(this_ + 0x68);
    *(f32*)(this_ + 0x7C) = *(f32*)(this_ + 0x6C);
    *(s32*)(this_ + 0xB8) = 1;
    *(s32*)(this_ + 0xB0) = 0x06040304;
    *(s32*)(this_ + 0x118) = 0;
    *(s32*)(this_ + 0xBC) = 3;
    AnmSeqCtrl_SetSequenceTable(this_ + 0x244, lbl_80539F28, 1);
    AnmSeqCtrl_SetSeq(this_ + 0x244, 0, 2, 0);
    AnmSeqCtrl_SetFrame(this_ + 0x244, lbl_8053C8B8);
}

extern "C" void* fn_8011E650(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_8049DE18;
        ReleaseEmitter(*(void**)(p + 0x27c));
        *(s32*)(p + 0x27c) = 0;
        if (p + 0x244 != 0) {
            if (p + 0x268 != 0) {
                *(void**)(p + 0x268) = lbl_8049CC34;
            }
        }
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_8011E6E0(char* p) {
    __ct__5ActorFv(p);
    *(void**)p = lbl_8049DE18;
    *(s32*)(p + 0x230) = 0;
    *(s32*)(p + 0x234) = 0;
    *(s32*)(p + 0x238) = 0;
    *(s32*)(p + 0x23c) = 0;
    *(f32*)(p + 0x240) = lbl_8053C8BC;
    fn_801D267C(p + 0x244);
    *(s32*)(p + 0x27c) = 0;
    return p;
}

// Construct each uninitialized JAS memory pool and register its destructor.
void __sinit_ICWL_8011DA20_cpp(void) {}
#include "JSystem/JAudio/JASFakeMatchFSA.h"
