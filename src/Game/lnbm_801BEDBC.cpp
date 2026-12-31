// Game TU 801BEDBC-801BF810 (LNBM). Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
// Only functions that re-verify byte-exact are included; the rest remain asm.
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Vec.h"
extern "C" void* SpawnParticleEffect(u32 id, void* pos, u32 kind, u32 a, s32 b, u32 c, u32 d, u32 e, f32 scale);
extern "C" void Actor_PlaySound(void* this_, u32 id, u32 c);
extern "C" u32 getMapCellType(void* p);
extern "C" u8 Tile_IsBlockedAt(void* a, void* b, u32 c);
extern "C" u8* fn_8020D58C(void);
extern "C" u8 fn_8020D6AC(void* obj, void* a, void* b, u32 c, u32 d);
extern "C" void ItemBase_Init(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void UpdateEmitterPosition(void* h, void* pos, u32 a, u32 b, u32 c);
extern "C" void SetParticleEmitterAngle(void* h, f32 angle);
extern "C" void* GetAreaManager(void);
extern "C" u8 fn_801CCC78(void* pos, s32 room);
extern "C" void fn_802A20F0(void* h, void* pos, s32 a, s32 b, u32 c, u32 d);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern void* lbl_8053AC98;
extern const f32 lbl_8053ED04;
extern const f32 lbl_8053ED08;
extern const f32 lbl_8053ED0C;
extern void* lbl_804A4808[];
extern void* lbl_8049CC34[];
extern const f32 lbl_8053ED00;
extern const f32 lbl_8053ED18;
extern const f32 lbl_8053ED1C;
extern const f32 lbl_8053ED20;

extern "C" void __construct_array(void* ptr, void* ctor, void* dtor, u32 size, u32 n);
extern "C" void* fn_801D0F40(void* this_);
extern void* lbl_804A4188[];

extern "C" void fn_801BEDBC(u8* this_) {
    if (this_[0x11c] != 0 && !(*(u32*)(this_ + 0x230) & 0x2000)) {
        SpawnParticleEffect(*(u32*)(this_ + 0x4), this_ + 0xc, 0x1e, 0, -1, 0, 0, 1, lbl_8053ED00);
        SpawnParticleEffect(*(u32*)(this_ + 0x4), this_ + 0xc, 0x1f, 0, 0, 0, 0, 1, lbl_8053ED00);
        Actor_PlaySound(this_, 0x30061, 0);
        *(u32*)(this_ + 0x230) |= 0x2000;
    }
}

// Visible area of a room: TV rooms (0-7) and GBA rooms have different sizes.
static inline f32* lnbmRoomBounds(s32 room) {
    u8* mgr = (u8*)GetAreaManager();
    return (f32*)(room < 8 ? mgr + 0xcc : mgr + 0xdc);
}

// Hits the tiles under the four corners of the collision box.
static inline void lnbmHitTiles(u8* this_) {
    const JGeometry::TVec3<f32>* pos = (JGeometry::TVec3<f32>*)(this_ + 0xc);
    f32* box = (f32*)(this_ + 0x80);
    JGeometry::TVec3<f32> corner(*pos);
    corner.x = pos->x + box[0];
    for (s32 i = 0; i < 2; i++) {
        corner.y = pos->y + box[1];
        for (s32 j = 0; j < 2; j++) {
            if (fn_801CCC78(&corner, *(s32*)(this_ + 4))) {
                fn_802A20F0(lbl_8053AC98, &corner, -1, *(s32*)(this_ + 4), 0, 0);
            }
            corner.y += box[3] - box[1];
        }
        corner.x += box[2] - box[0];
    }
}

inline void* lnbmMgr() { u8* m = fn_8020D58C(); return m + m[1] * 0x784 + 4; }



#pragma opt_lifetimes reset
#pragma opt_propagation off
extern "C" BOOL fn_801BEE6C(void* raw, int id, f32* pos) {
    u32 room;
    ItemBase* this_ = (ItemBase*)raw;
    BOOL result;
    void* a = (void*)id;
    f32* b = pos;
    switch ((u16)getMapCellType(b)) {
    case 3: case 13: case 14: return FALSE;
    }
    result = TRUE;
    if (!Tile_IsBlockedAt(b, a, 0)) {
        room = *(u32*)((u8*)this_ + 0x90);
        u8* mgr = fn_8020D58C();
        if (!fn_8020D6AC(mgr + mgr[1] * 0x784 + 4, a, b, room, 0)) result = FALSE;
    }
    return result;
}
#pragma opt_propagation reset
#pragma opt_lifetimes off
// Advances the bomb and its trail, and queues removal when it hits a tile or leaves the room.
extern "C" void fn_801BEF40(u8* bomb) {
    if (*(u32*)(bomb + 0x230) & 0x2000) {
        ReleaseEmitter(*(void**)(bomb + 0x2a8));
        *(void**)(bomb + 0x2a8) = 0;
        bomb[0x11c] = 0;
        return;
    }
    *(s32*)(bomb + 0x24c) += 1;
    if (*(s32*)(bomb + 0x24c) < 0) {
        *(s32*)(bomb + 0x24c) = 0;
    }
    if (!(*(volatile u32*)(bomb + 0x230) & 0x400)) {
        *(u32*)(bomb + 0x230) |= 0x400;
        ((ItemBase*)bomb)->v19();
        return;
    }
    JGeometry::TVec3<f32>* position = (JGeometry::TVec3<f32>*)(bomb + 0xc);
    position->add(*(JGeometry::TVec3<f32>*)(bomb + 0x3c));
    if (*(void**)(bomb + 0x2a8) != 0) {
        u32 emitterMode = 1;
        if (*(s32*)(bomb + 0x24c) < 2) {
            emitterMode = *(u16*)(bomb + 0x94);
        }
        UpdateEmitterPosition(*(void**)(bomb + 0x2a8), bomb + 0xc, 0, emitterMode, 1);
        f32 headingRadians = JMath::atanTable_.atan2_(*(f32*)(bomb + 0x3c), *(f32*)(bomb + 0x40));
        s16 headingUnits = headingRadians * lbl_8053ED04;
        SetParticleEmitterAngle(*(void**)(bomb + 0x2a8), lbl_8053ED08 * (lbl_8053ED0C * headingUnits));
    }
    if (!ItemBase_inArea(lnbmRoomBounds(*(s32*)(bomb + 0x4)), &position->x)) {
        *(u32*)(bomb + 0x230) |= 0x2000;
        return;
    }
    f32* collisionBox = (f32*)(bomb + 0x80);
    JGeometry::TVec3<f32> minXMinY, maxXMinY, minXMaxY, maxXMaxY;
    if ((minXMinY.set(position->x + collisionBox[0], position->y + collisionBox[1], position->z), (u8)((ItemBase*)bomb)->v17(*(s32*)(bomb + 4), &minXMinY.x)) ||
        (maxXMinY.set(position->x + collisionBox[2], position->y + collisionBox[1], position->z), (u8)((ItemBase*)bomb)->v17(*(s32*)(bomb + 4), &maxXMinY.x)) ||
        (minXMaxY.set(position->x + collisionBox[0], position->y + collisionBox[3], position->z), (u8)((ItemBase*)bomb)->v17(*(s32*)(bomb + 4), &minXMaxY.x)) ||
        (maxXMaxY.set(position->x + collisionBox[2], position->y + collisionBox[3], position->z), (u8)((ItemBase*)bomb)->v17(*(s32*)(bomb + 4), &maxXMaxY.x))) {
        lnbmHitTiles(bomb);
        SpawnParticleEffect(*(s32*)(bomb + 4), bomb + 0xc, 0x1e, 0, -1, 0, 0, 1, lbl_8053ED00);
        SpawnParticleEffect(*(s32*)(bomb + 4), bomb + 0xc, 0x1f, 0, 0, 0, 0, 1, lbl_8053ED00);
        Actor_PlaySound(bomb, 0x30061, 0);
        *(u32*)(bomb + 0x230) |= 0x2000;
        return;
    }
    Actor_HitOverlappingPlayers(bomb, *(s32*)(bomb + 0x114), -1, 1);
}
#pragma opt_propagation reset
extern "C" void fn_801BF464(u8* this_) {
    ItemBase_Init(this_);
    f32 a = lbl_8053ED18;
    f32 c = lbl_8053ED00;
    f32 b = lbl_8053ED1C;
    f32 d = lbl_8053ED20;
    *(f32*)(this_ + 0x60) = a;
    *(f32*)(this_ + 0x64) = a;
    *(f32*)(this_ + 0x68) = b;
    *(f32*)(this_ + 0x6c) = b;
    *(f32*)(this_ + 0x70) = c;
    *(f32*)(this_ + 0x74) = c;
    *(f32*)(this_ + 0x78) = d;
    *(f32*)(this_ + 0x7c) = d;
    *(f32*)(this_ + 0x80) = d;
    *(f32*)(this_ + 0x84) = d;
    *(f32*)(this_ + 0x88) = c;
    *(f32*)(this_ + 0x8c) = c;
    *(u32*)(this_ + 0xb0) = 0;
    *(u32*)(this_ + 0x98) = 2;
    *(u32*)(this_ + 0x230) |= 0x280;
    *(u32*)(this_ + 0x108) = 1000;
    *(u32*)(this_ + 0x244) = *(u32*)(this_ + 0x108);
    this_[0x194] = 1;
    *(u32*)(this_ + 0x114) = 2;
    *(u32*)(this_ + 0x24c) = 0;
}

extern "C" void* fn_801BF50C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        char* p = (char*)this_;
        *(void**)p = lbl_804A4188;
        ReleaseEmitter(*(void**)(p + 0x2a8));
        if (this_ != 0) {
            *(void**)p = lbl_804A4808;
            if (p + 0x270 != 0) {
                if (p + 0x294 != 0) {
                    *(void**)(p + 0x294) = lbl_8049CC34;
                }
            }
            __dt__5ActorFv(this_, 0);
        }
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void* fn_801BF5A8(void* this_) {
    fn_801D0F40(this_);
    *(void**)this_ = lbl_804A4188;
    *(s32*)((char*)this_ + 0x2a8) = 0;
    return this_;
}

extern "C" void UpdateEmitterPosition(void* h, void* pos, u32 a, u32 b, u32 c);
extern "C" void SetParticleEmitterAngle(void* h, f32 angle);
extern const f32 lbl_8053ED04;
extern const f32 lbl_8053ED08;
extern const f32 lbl_8053ED0C;

extern "C" void fn_801BF380(u8* this_) {
    *(void**)(this_ + 0x2a8) = SpawnParticleEffect(*(u32*)(this_ + 0x4), this_ + 0xc, 0x1b, 0, *(u16*)(this_ + 0x94), 0, 0, 1, lbl_8053ED00);
    if (*(void**)(this_ + 0x2a8) != 0) {
        u32 n = 1;
        if (*(s32*)(this_ + 0x24c) < 2) {
            n = *(u16*)(this_ + 0x94);
        }
        UpdateEmitterPosition(*(void**)(this_ + 0x2a8), this_ + 0xc, 0, n, 1);
        f32 r = JMath::atanTable_.atan2_(*(f32*)(this_ + 0x3c), *(f32*)(this_ + 0x40));
        s16 ang = r * lbl_8053ED04;
        SetParticleEmitterAngle(*(void**)(this_ + 0x2a8), lbl_8053ED08 * (lbl_8053ED0C * ang));
    }
}

// Initialize each shared JAS pool once and register its destructor.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
