#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "JSystem/JAudio/JASFakeMatchFSA.h"
#include "JSystem/JGeometry/Vec.h"


extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_804AB3A8[];
struct FsaParam {
    s32 w0;
    s32 w1;
    s32 w2;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 b8;
    u8 b9;
    u8 b10;
    s32 w3;
    u8 b11;
    u8 b12;
    u8 b13;
    s32 w4;
    s32 w5;
    s32 w6;
};

struct ResMgr803239A0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* getRes(u32 type, const char* name);
};

extern "C" void* gGameContext;
extern "C" void* gGraphicsMgr;
extern "C" const f32 lbl_80541B70;
extern "C" char lbl_8047184C[];
extern "C" void Actor_SyncSpriteToGba(void*, s32, void*, s32, s32, s32, s32, s32, s32, s32);
extern "C" void Map_DrawSpriteFrame(void*, void*, void*, f32, f32, s32, void*);
extern "C" void* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* slot, s32 room, void* pos, s32 id, void* ext);
extern "C" s32 getMapCellType(void* pos, s32 room);
extern "C" u16 getMapTileId(void* pos, s32 room);
extern "C" void* GetAreaManager(void);
extern "C" s32 lbl_80541B68;
extern "C" s32 lbl_80541B6C;
extern "C" const f32 lbl_80541B74;
extern "C" const f32 lbl_80541B78;
extern "C" const f32 lbl_80541B7C;
extern "C" const f32 lbl_80541B80;
extern "C" const f32 lbl_80541B84;
extern "C" void fn_803239A0(char* this_) {
    DrawRec rec;
    ((u8*)&rec.w10)[3] = (s32)*(f32*)(this_ + 0x234);
    rec.b1d = 0;
    rec.b1c = 0;
    rec.b20 = 0;
    if (*(u16*)(this_ + 0x94) == 1 && *(s32*)(this_ + 4) < 8) {
        void* res = (*(ResMgr803239A0**)((char*)gGameContext + GAME_UI_ARCHIVE))->getRes(0x534F4220, lbl_8047184C);
        Map_DrawSpriteFrame(*(void**)((char*)gGraphicsMgr + 0x20), this_ + 0xc, res, lbl_80541B70, lbl_80541B70, 0xe7, &rec);
    }
    Actor_SyncSpriteToGba(*(void**)(this_ + 0x198), *(s32*)(this_ + 4), this_ + 0xc, 0xe7, 0, 2, -1, 0, 0, 0);
}

#include "Game/Actor.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JParticle/JPAEmitter.h"
extern "C" void* SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_801F26CC(void*, void*);
extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void*, s32);
extern "C" s32 Actor_ResolveTerrainCollision(void*, void*, u32);
extern "C" u8 fn_801F2A10(void*, u32, u32, u32, u32);
extern "C" void* Actor_CreateByID(void*, u32, s32, void*, void*, s32, s32);
extern "C" void Actor_PlaySound(void*, u32, void*);
extern "C" u8 fn_802DE9A0();
extern "C" u8 fn_802DEB58();
extern "C" u8 fn_80225000(void*, s32);
extern "C" u8 fn_80224D0C(void*, s32);
extern "C" u8 fn_80224A04(void*, s32);
extern "C" u8 Player_IsEnabled(s32);
extern "C" u8 isSamePlayerGroup(s32, u32);
extern "C" u8 fn_8023B190(s32, void*, s32);
extern "C" void HitPlayerGroup(s32, s32, void*, s32);
extern "C" void Camera_AddFocusPoint(void*, void*);
extern "C" void ApproachClamped(void*, f32, f32, f32);
extern "C" char lbl_80471840[];

// The mark left where the projectile hits: a particle on the TV, an actor on a GBA.
static inline void spawnHitMark(char* this_) {
    s32 room = *(s32*)(this_ + 4);
    if (room < 8) {
        SpawnParticleEffect(room, this_ + 0xc, lbl_80541B70, 0x339, 0, 1, 0, 0, 1);
    } else {
        Actor_CreateByID(GetActorPool(), 'HTMK', room, this_ + 0xc, 0, -1, -1);
    }
}

static inline u8 roomMoveFlag(s32 room) {
    const u8* __restrict state = (u8*)GetAreaManager() + 0x10000;
    return state[room + 0x31df];
}

#pragma opt_lifetimes off
extern "C" void fn_80323B68(char* this_) {
    if (*(u8*)(this_ + 0x278) != roomMoveFlag(*(s32*)(this_ + 4))) {
        if (roomMoveFlag(*(s32*)(this_ + 4)) == 0) {
            switch (*(u32*)(this_ + 0x98)) {
            case 0:
                *(f32*)(this_ + 0x3c) = lbl_80541B74;
                *(f32*)(this_ + 0x40) = lbl_80541B78;
                *(f32*)(this_ + 0x44) = lbl_80541B78;
                break;
            case 1:
                *(f32*)(this_ + 0x3c) = lbl_80541B7C;
                *(f32*)(this_ + 0x40) = lbl_80541B78;
                *(f32*)(this_ + 0x44) = lbl_80541B78;
                break;
            case 2:
                *(f32*)(this_ + 0x3c) = lbl_80541B78;
                *(f32*)(this_ + 0x40) = lbl_80541B74;
                *(f32*)(this_ + 0x44) = lbl_80541B78;
                break;
            case 3:
                *(f32*)(this_ + 0x3c) = lbl_80541B78;
                *(f32*)(this_ + 0x40) = lbl_80541B7C;
                *(f32*)(this_ + 0x44) = lbl_80541B78;
                break;
            case 4:
                *(f32*)(this_ + 0x3c) = lbl_80541B80;
                *(f32*)(this_ + 0x40) = lbl_80541B80;
                *(f32*)(this_ + 0x44) = lbl_80541B78;
                break;
            case 5:
                *(f32*)(this_ + 0x3c) = lbl_80541B84;
                *(f32*)(this_ + 0x40) = lbl_80541B80;
                *(f32*)(this_ + 0x44) = lbl_80541B78;
                break;
            case 6:
                *(f32*)(this_ + 0x3c) = lbl_80541B80;
                *(f32*)(this_ + 0x40) = lbl_80541B84;
                *(f32*)(this_ + 0x44) = lbl_80541B78;
                break;
            case 7:
                *(f32*)(this_ + 0x3c) = lbl_80541B84;
                *(f32*)(this_ + 0x40) = lbl_80541B84;
                *(f32*)(this_ + 0x44) = lbl_80541B78;
                break;
            }
            if (*(u16*)(this_ + 0x94) == 1) {
                *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x270);
            }
            *(f32*)(this_ + 0x14) = *(f32*)(this_ + 0x274);
        } else {
            *(f32*)(this_ + 0x14) = lbl_80541B78;
            *(f32*)(this_ + 0x44) = lbl_80541B78;
        }
    }
    *(u8*)(this_ + 0x278) = roomMoveFlag(*(s32*)(this_ + 4));
    ((JGeometry::TVec3<f32>*)(this_ + 0xc))->add(*(JGeometry::TVec3<f32>*)(this_ + 0x3c));
    switch (*(s32*)(this_ + 0x230)) {
    case 0: {
        if (*(s32*)(this_ + 0x240) == 0) *(u8*)(this_ + 0x11c) = 0;
        if (*(u16*)(this_ + 0x94) == 0) {
            u8* emitter = *(u8**)(this_ + 0x26c);
            if (emitter) {
                *(f32*)(emitter + 0xa4) = *(f32*)(this_ + 0xc);
                *(f32*)(emitter + 0xa8) = *(f32*)(this_ + 0x10);
                *(f32*)(emitter + 0xac) = *(f32*)(this_ + 0x14);
            } else *(void**)(this_ + 0x26c) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_80541B70, 0x35d, 0, 1, 0, 0, 1);
        }
        s32 index = fn_801F26CC(this_, lbl_80471840);
        if (index >= 0) {
            u8* other = (u8*)ActorPool_GetByHandle(GetActorPool(), index);
            if (other && (*(u32*)(other + 0x1a0) == 'FLME' || (*(u32*)(other + 0x1a0) == 'BLZ2' && *(u16*)(other + 0x94) == 1))) ((Actor*)this_)->detach();
        }
        if (*(u8*)(this_ + 0x268) == 1) --*(s32*)(this_ + 0x260);
        *(u8*)(this_ + 0x269) = *(u8*)(this_ + 0x268);
        *(u8*)(this_ + 0x268) = 0;
        JGeometry::TVec3<f32> collision;
        collision.zero();
        s32 hit = Actor_ResolveTerrainCollision(this_, &collision, 0) & 0xff;
        if ((*(u8*)(this_ + 0x26a) == 0 && fn_801F2A10(this_, *(u32*)(this_ + 0x90), *(u32*)(this_ + 0x98), 0, 0)) || *(s32*)(this_ + 0x108) == 0 || hit) {
            spawnHitMark(this_);
            if (hit) {
                if (lbl_80541B78 != collision.x) {
                    *(f32*)(this_ + 0x3c) *= -0.3f;
                    *(f32*)(this_ + 0x40) *= 0.3f;
                    *(f32*)(this_ + 0x44) = 2.0f;
                } else {
                    *(f32*)(this_ + 0x3c) *= 0.3f;
                    *(f32*)(this_ + 0x40) *= -0.3f;
                    *(f32*)(this_ + 0x44) = 2.0f;
                }
            }
            Actor_PlaySound(this_, 0x30027, 0);
            *(s32*)(this_ + 0x23c) = 100;
            *(s32*)(this_ + 0x108) = 0;
            *(s32*)(this_ + 0x230) = 1;
            break;
        }
        if (*(f32*)(this_ + 0x14) < lbl_80541B78) {
            s32 kind = getMapCellType(this_ + 0xc, *(s32*)(this_ + 4)) & 0xffff;
            getMapTileId(this_ + 0xc, *(s32*)(this_ + 4));
            if (kind == 12 || kind == 3) { *(u8*)(this_ + 0x11c) = 0; break; }
            if (kind == 14) {
                s32 effect1, effect2;
                if (fn_802DE9A0() == 1) {
                    effect1 = 0x2a9; effect2 = 0x2aa;
                    Actor_PlaySound(this_, 0x30061, 0);
                } else if (fn_802DEB58()) {
                    effect1 = 0x45e; effect2 = 0x45f;
                    Actor_PlaySound(this_, 0x50042, 0);
                } else { *(u8*)(this_ + 0x11c) = 0; break; }
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0.75f, effect1, -1, 1, 0, 0, 1);
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0.75f, effect2, 0, 0, 0, 0, 1);
                *(u8*)(this_ + 0x11c) = 0; break;
            }
            if (kind == 13 || kind == 0x39) {
                SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 0.75f, 0x3d0, 0, 1, 0, 0, 1);
                Actor_PlaySound(this_, 0x50041, 0);
                *(u8*)(this_ + 0x11c) = 0; break;
            }
            *(f32*)(this_ + 0x14) = lbl_80541B78;
            *(f32*)(this_ + 0x3c) *= 0.5f;
            *(f32*)(this_ + 0x40) *= 0.5f;
            *(f32*)(this_ + 0x44) = 1.2f;
            *(s32*)(this_ + 0x23c) = 100;
            *(s32*)(this_ + 0x108) = 0;
            if (fn_80225000(this_ + 0xc, *(s32*)(this_ + 4)) == 1) Actor_PlaySound(this_, 0x50074, 0);
            else if (fn_80224D0C(this_ + 0xc, *(s32*)(this_ + 4)) == 1) Actor_PlaySound(this_, 0x50072, 0);
            else if (fn_80224A04(this_ + 0xc, *(s32*)(this_ + 4)) == 1) Actor_PlaySound(this_, 0x50073, 0);
            else Actor_PlaySound(this_, 0x50075, 0);
            spawnHitMark(this_);
            *(s32*)(this_ + 0x230) = 1;
            break;
        }
        if (*(u16*)(this_ + 0x94) == 1) {
            if (roomMoveFlag(*(s32*)(this_ + 4)) == 0) *(f32*)(this_ + 0x44) -= 0.1;
            else {
                *(f32*)(this_ + 0x270) -= 0.1f;
                *(f32*)(this_ + 0x40) += 0.1;
            }
        }
        JGeometry::TBox2<f32> box;
        box.i.x = *(f32*)(this_ + 0x60); box.i.y = *(f32*)(this_ + 0x64);
        box.f.x = *(f32*)(this_ + 0x68); box.f.y = *(f32*)(this_ + 0x6c);
        box.addPos(*(f32*)(this_ + 0xc), *(f32*)(this_ + 0x10));
        if (*(u8*)(this_ + 0x26a) == 0) {
            for (s32 i = 0; i < 4; i++) {
                if (Player_IsEnabled(i) && !isSamePlayerGroup(i, *(u32*)(this_ + 0x90)) && fn_8023B190(i, &box, *(s32*)(this_ + 4))) {
                    JGeometry::TVec2<f32> center;
                    center.x = box.f.x + 0.5f * (box.i.x - box.f.x);
                    center.y = box.f.y + 0.5f * (box.i.y - box.f.y);
                    if (*(u16*)(this_ + 0x94) == 0 && ((u8*)gGameContext)[0x7f] == 0) {
                        HitPlayerGroup(i, 1, &center, 1); *(u8*)(this_ + 0x11c) = 0;
                    } else {
                        HitPlayerGroup(i, 0, &center, 11); *(u8*)(this_ + 0x11c) = 0;
                    }
                    *(u8*)(this_ + 0x26a) = 1;
                }
            }
        }
        if (*(s32*)(this_ + 0x24c) != *(s32*)(this_ + 0x25c)) *(s32*)(this_ + 0x24c) = *(s32*)(this_ + 0x25c);
        if (*(s32*)(this_ + 4) < 8) Camera_AddFocusPoint(*(void**)((u8*)gGraphicsMgr + 0x24), this_ + 0xc);
        break;
    }
    case 1: {
        ApproachClamped(this_ + 0x234, lbl_80541B78, 0.5f, 10.0f);
        if (*(u16*)(this_ + 0x94) == 0) {
            u8* emitter = *(u8**)(this_ + 0x26c);
            if (emitter) {
                *(f32*)(emitter + 0xa4) = *(f32*)(this_ + 0xc);
                *(f32*)(emitter + 0xa8) = *(f32*)(this_ + 0x10);
                *(f32*)(emitter + 0xac) = *(f32*)(this_ + 0x14);
                (*(u8**)(this_ + 0x26c))[0xbb] = (u8)*(f32*)(this_ + 0x234);
            } else {
                *(void**)(this_ + 0x26c) = SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_80541B70, 0x35d, 0, 1, 0, 0, 1);
                emitter = *(u8**)(this_ + 0x26c);
                if (emitter) emitter[0xbb] = (u8)*(f32*)(this_ + 0x234);
            }
        }
        *(f32*)(this_ + 0x44) -= 0.3f;
        if ((*(u8*)(this_ + 0x278) == 0 && *(f32*)(this_ + 0x14) < lbl_80541B78) ||
            *(s32*)(this_ + 0x23c) == 0 || *(f32*)(this_ + 0x234) < lbl_80541B74) *(u8*)(this_ + 0x11c) = 0;
        break;
    }
    }
    if (*(s32*)(this_ + 0x238) > 0) --*(s32*)(this_ + 0x238);
    if (*(s32*)(this_ + 0x23c) > 0) --*(s32*)(this_ + 0x23c);
    if (*(s32*)(this_ + 0x240) > 0) --*(s32*)(this_ + 0x240);
    if (*(s32*)(this_ + 0x244) > 0) --*(s32*)(this_ + 0x244);
    if (*(s32*)(this_ + 0x248) > 0) --*(s32*)(this_ + 0x248);
}
#pragma opt_lifetimes reset
extern "C" void* fn_80324570(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804AB3A8;
        ReleaseEmitter(*(void**)(this_ + 0x26c));
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// Check the proposed position against actor hit rectangles and room tile collision rules.
extern "C" s32 fn_803245DC(char* actor, s32 room, void* position) {
    s32 excludedActorTypes[2];
    excludedActorTypes[0] = lbl_80541B68;
    excludedActorTypes[1] = lbl_80541B6C;
    s32 actorHandle = *(s32*)(actor + 0x198);
    u8* hitRectManager = (u8*)fn_8020D58C();
    int tileRoom = room;
    if (fn_8020D6AC(hitRectManager + hitRectManager[1] * 0x784 + 4, room, position, actorHandle, excludedActorTypes) == 1) {
        return 1;
    }
    s32 tileKind = (u16)getMapCellType(position, room);
    s32 tileAttribute = (u16)getMapTileId(position, room);
    if ((u32)(tileKind - 0x10) <= 7 || (tileAttribute >= 0x140 && tileAttribute <= 0x15f)) {
        if (*(s32*)(actor + 0x250) == 0) {
            *(s32*)(actor + 0x250) = 1;
            *(s32*)(actor + 0x260) = 6;
            *(u8*)(actor + 0x268) = 1;
            *(u8*)(actor + 0x269) = 1;
            return 0;
        }
        if (*(u16*)(actor + 0x94) == 0) {
            *(u8*)(actor + 0x268) = 1;
            if (*(u8*)(actor + 0x268) != *(u8*)(actor + 0x269)) {
                return 1;
            }
        }
    }
    if (*(u16*)(actor + 0x94) == 0 && *(s32*)(actor + 0x250) == 1) {
        return 0;
    }
    if ((u32)(tileAttribute - 0x230) <= 1 || tileAttribute == 0x234) {
        *(s32*)(actor + 0x250) = 0;
        return 0;
    }
    if (tileKind != 0 && tileKind != 4 && tileKind != 5 && tileKind != 6 && tileKind != 7 && tileKind != 2 && tileKind != 3 && tileKind != 0x50 && tileKind != 0xe && tileKind != 0xc && tileKind != 0x27 && tileKind != 0x28 && tileKind != 0x29 && tileKind != 0x2a && tileKind != 0x2b && tileKind != 0x2c && tileKind != 0x2d && tileKind != 0x2e && tileKind != 0x2f && tileKind != 0x20 && tileKind != 0xd && tileKind != 0x23 && tileKind != 0x39 && tileKind != 0x3a && tileKind != 0x3b && tileKind != 0x4c && tileKind != 0x4d && tileKind != 0x4e && tileKind != 0x4f && tileKind != 0x24) {
        if ((u32)(tileKind - 7) <= 1 || tileKind == 10) {
            if (*(s32*)(actor + 0x98) == 1) {
                return 0;
            }
            if (*(s32*)(actor + 0x250) == 0) {
                *(s32*)(actor + 0x264) = *(s32*)(actor + 0x264) + 1;
                if (*(s32*)(actor + 0x264) > 0x14) {
                    return 1;
                }
            }
            return 0;
        }
        if (tileKind == 6 || tileKind == 9 || tileKind == 0xb) {
            if (*(s32*)(actor + 0x98) == 0) {
                return 0;
            }
            if (*(s32*)(actor + 0x250) == 0) {
                *(s32*)(actor + 0x264) = *(s32*)(actor + 0x264) + 1;
                if (*(s32*)(actor + 0x264) > 0x14) {
                    return 1;
                }
            }
            return 0;
        }
        if (tileKind == 4) {
            if (*(s32*)(actor + 0x98) == 2) {
                return 0;
            }
            if (*(s32*)(actor + 0x250) == 0) {
                *(s32*)(actor + 0x264) = *(s32*)(actor + 0x264) + 1;
                if (*(s32*)(actor + 0x264) > 0x14) {
                    return 1;
                }
            }
            return 0;
        }
        if (tileKind == 5) {
            if (*(s32*)(actor + 0x98) == 3) {
                return 0;
            }
            if (*(s32*)(actor + 0x250) == 0) {
                *(s32*)(actor + 0x264) = *(s32*)(actor + 0x264) + 1;
                if (*(s32*)(actor + 0x264) > 0x14) {
                    return 1;
                }
            }
            return 0;
        }
        if ((u16)getMapTileId(position, tileRoom) == 0x3a || (u16)getMapTileId(position, tileRoom) == 0x3d) {
            *(s32*)(actor + 0x250) = 0;
            return 0;
        }
        if (tileKind == 0x25) {
            if (*(s32*)(actor + 0x250) == 0 && ((u8*)GetAreaManager())[0x171] == 0) {
                return 1;
            }
            *(s32*)(actor + 0x250) = 0;
            return 0;
        }
        if (tileKind == 0x26) {
            if (*(s32*)(actor + 0x250) == 0 && ((u8*)GetAreaManager())[0x171] == 1) {
                return 1;
            }
            *(s32*)(actor + 0x250) = 0;
            return 0;
        }
        if (*(s32*)(actor + 0x250) == 0 && (tileKind != 0x22 || ((u8*)GetAreaManager())[0x170] == 1)) {
            return 1;
        }
        if (*(s32*)(actor + 0x250) != 0) {
            return 0;
        }
    }
    if (*(s32*)(actor + 0x250) == 1) {
        *(u8*)(actor + 0x268) = 1;
        if (*(s32*)(actor + 0x260) < 0) {
            *(s32*)(actor + 0x260) = 0;
            *(s32*)(actor + 0x250) = 0;
        }
    }
    return 0;
}

extern "C" void* GetAreaManager(void);
extern "C" void* SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" const f32 lbl_80541B74;
extern "C" const f32 lbl_80541B78;
extern "C" const f32 lbl_80541B7C;
extern "C" const f32 lbl_80541B80;
extern "C" const f32 lbl_80541B84;
extern "C" const f32 lbl_80541B90;
extern "C" const f32 lbl_80541BB0;
extern "C" const f32 lbl_80541BB4;
extern "C" const f32 lbl_80541BB8;
extern "C" const f32 lbl_80541BBC;
extern "C" const f32 lbl_80541BC0;
extern "C" const f32 lbl_80541BC4;
/* Initialises the projectile from its spawn parameter (+0x90): bits 4-6 pick one of eight
 * flight directions (velocity at +0x3c), bits 8-9 the kind (+0x94), bits 0-1 stay as the
 * parameter. Kind 1 gets a random height or fall speed, kind 0 a trail particle. */
extern "C" void Projectile_Init(char* self) {
    s32 room;
    f32 b;
    f32 a;
    f32 boxMax = lbl_80541B90;
    f32 boxMin = lbl_80541BB0;
    *(u32*)(self + 0x98) = (*(u32*)(self + 0x90) >> 4) & 7;
    *(u16*)(self + 0x94) = (*(u32*)(self + 0x90) >> 8) & 3;
    *(u32*)(self + 0x90) = *(u32*)(self + 0x90) & 3;
    *(u8*)(self + 0x268) = 0;
    *(u8*)(self + 0x269) = 0;
    *(void**)(self + 0x26c) = 0;
    *(f32*)(self + 0x80) = boxMin;
    *(f32*)(self + 0x84) = boxMin;
    *(f32*)(self + 0x88) = boxMax;
    *(f32*)(self + 0x8c) = boxMax;
    *(u32*)(self + 0x24c) = 0;
    *(u32*)(self + 0x250) = 0;
    *(u32*)(self + 0x254) = 0;
    *(u32*)(self + 0x238) = 0;
    *(u32*)(self + 0x23c) = 0;
    *(u32*)(self + 0x240) = 0;
    *(u32*)(self + 0x244) = 0;
    *(u32*)(self + 0x248) = 0;
    switch (*(u32*)(self + 0x98)) {
    case 0:
        ((JGeometry::TVec3f*)(self + 0x3c))->set(lbl_80541B74, lbl_80541B78, lbl_80541B78);
        break;
    case 1:
        ((JGeometry::TVec3f*)(self + 0x3c))->set(lbl_80541B7C, lbl_80541B78, lbl_80541B78);
        break;
    case 2:
        ((JGeometry::TVec3f*)(self + 0x3c))->set(lbl_80541B78, lbl_80541B74, lbl_80541B78);
        break;
    case 3:
        ((JGeometry::TVec3f*)(self + 0x3c))->set(lbl_80541B78, lbl_80541B7C, lbl_80541B78);
        break;
    case 4:
        ((JGeometry::TVec3f*)(self + 0x3c))->set(lbl_80541B80, lbl_80541B80, lbl_80541B78);
        break;
    case 5:
        ((JGeometry::TVec3f*)(self + 0x3c))->set(lbl_80541B84, lbl_80541B80, lbl_80541B78);
        break;
    case 6:
        ((JGeometry::TVec3f*)(self + 0x3c))->set(lbl_80541B80, lbl_80541B84, lbl_80541B78);
        break;
    case 7:
        ((JGeometry::TVec3f*)(self + 0x3c))->set(lbl_80541B84, lbl_80541B84, lbl_80541B78);
        break;
    }
    *(f32*)(self + 0x234) = lbl_80541BB4;
    *(u32*)(self + 0x240) = 500;
    *(f32*)(self + 0x274) = lbl_80541B78;
    room = *(s32*)(self + 4);
    const u8* __restrict stage = (u8*)GetAreaManager() + 0x10000;
    *(u8*)(self + 0x278) = stage[room + 0x31df];
    if (*(u16*)(self + 0x94) == 1) {
        room = *(s32*)(self + 4);
        const u8* __restrict stage2 = (u8*)GetAreaManager() + 0x10000;
        if (stage2[room + 0x31df] == 0) {
            {
            /* random [0,1) from the game's LCG */
            char* game = (char*)gGameContext;
            *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            u32 bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
            f32 rand = *(f32*)&bits - lbl_80541B70;
            *(f32*)(self + 0x44) = lbl_80541BB8 + lbl_80541BBC * rand;
            }
        } else {
            u32 multiplier = 0x19660d;
            {
            char* game = (char*)gGameContext;
            *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * multiplier + 0x3c6ef35f;
            u32 bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
            f32 rand = *(f32*)&bits - lbl_80541B70;
            *(f32*)(self + 0x270) = lbl_80541BB8 + lbl_80541BBC * rand;
            }
            {
            char* game = (char*)gGameContext;
            *(u32*)(game + GAME_RNG_SEED) = *(u32*)(game + GAME_RNG_SEED) * multiplier + 0x3c6ef35f;
            u32 bits = (*(u32*)(game + GAME_RNG_SEED) >> 9) | 0x3f800000;
            f32 rand = *(f32*)&bits - lbl_80541B70;
            *(f32*)(self + 0x40) = *(f32*)(self + 0x40) - (lbl_80541BC0 + lbl_80541BC4 * rand);
            }
        }
    } else if (*(u16*)(self + 0x94) == 0 && *(void**)(self + 0x26c) == 0) {
        *(void**)(self + 0x26c) = SpawnParticleEffect(*(s32*)(self + 4), self + 0xc, lbl_80541B70, 0x35d, 0, 1, 0, 0, 1);
    }
    *(u32*)(self + 0x25c) = 0;
    *(u32*)(self + 0x260) = 0;
    *(u32*)(self + 0x264) = 0;
    *(u32*)(self + 0x108) = 10000;
    *(u32*)(self + 0x230) = 0;
    *(u8*)(self + 0x26a) = 0;
}



