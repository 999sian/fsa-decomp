// MOZO actor. TU 80166BD0-80167938.
// Functions: draw (slot 6, TODO), update (slot 3, TODO), init (slot 1),
// child release, dtor.
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" double sin(double);
extern "C" double cos(double);
extern "C" void Actor_DrawSprite(void* actor, const char* file, s32 idx, void* rec, f32 sx, f32 sy, s32 mode);
extern "C" void Map_DrawSpriteFrame(void* map, void* pos, void* res, s32 idx, void* rec, f32 sx, f32 sy);
extern u8* gGameContext;
extern const f32 lbl_8053D7F8;
extern char* gGraphicsMgr;
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern "C" s32 fn_801F3D94(void* this_, s32 a);
extern "C" u8 fn_801F305C(void* this_);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" void Actor_PlaySound(void* this_, u32 code, s32 z);
extern "C" void Actor_HitOverlappingPlayers(void* this_, s32 a, s32 b, s32 c);
extern "C" u16 getMapCellType(void* p, s32 room);
extern "C" void* SpawnParticleEffect(s32 map, void* pos, f32 f, s32 id, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void detach__5ActorFv(void* this_);
extern const s32 lbl_804A0650[];
extern const s32 lbl_804A0638[];
extern "C" u8 sincosTable___5JMath[];

struct MozoResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};

static inline f32 mozoSin(f32 x) { return sin(x); }
static inline f32 mozoCos(f32 x) { return cos(x); }
static inline void mozoRotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = mozoSin(ax);
    f32 sy = mozoSin(ay);
    f32 sz = mozoSin(az);
    cx = mozoCos(ax);
    f32 cy = mozoCos(ay);
    f32 cz = mozoCos(az);
    f32 cc = cx * cz;
    f32 ss = sx * sy;
    f32 cs = cx * sz;
    m[0][0] = s * (cy * cz);
    m[1][0] = s * (cy * sz);
    m[2][0] = s * -sy;
    m[0][1] = s * (ss * cz - cs);
    m[1][1] = s * (ss * sz + cc);
    m[2][1] = s * (sx * cy);
    m[0][2] = s * (cc * sy + sx * sz);
    m[1][2] = s * (cs * sy - sx * cz);
    m[2][2] = s * (cx * cy);
}

static inline f32 mozoRand01() {
    u8* g = gGameContext;
    u32 x = *(u32*)(g + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
    *(u32*)(g + GAME_RNG_SEED) = x;
    u32 bits = (*(u32*)(g + GAME_RNG_SEED) >> 9) | 0x3f800000;
    return *(f32*)&bits - 1.0f;
}

// MOZO draw (vtable slot 6): in state 3 draws its sprite scaled and spun about Y on the TV screen; otherwise as a plain sprite.
extern "C" void fn_80166BD0(u8* this_) {
    if (*(s32*)(this_ + 0x230) == 3) { // state
        DrawRec drawRec;
        f32 mtx[3][4];
        f32 zero = 0.0f;
        mtx[0][3] = zero;
        mtx[1][3] = zero;
        mtx[2][3] = zero;
        f32 spinAngle = *(f32*)(this_ + 0x25c);
        f32 scale = *(f32*)(this_ + 0x258);
        mozoRotMtx(mtx, zero, spinAngle, zero, scale);
        drawRec.w18 = mtx;
        s32 spriteFrame = *(s32*)(this_ + 0x250) + 0x9d; // variant + first MOZO frame
        if (*(s32*)(this_ + 4) < 8) { // room on the TV, not a GBA
            void* sprites = (*(MozoResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', "enemy_gc_sob.bin");
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), this_ + 0xc, sprites, spriteFrame, &drawRec, 1.0f, 1.0f);
        }
    } else {
        Actor_DrawSprite(this_, "enemy_gc_sob.bin", *(s32*)(this_ + 0x250) + 0x9d, 0, 1.0f, 1.0f, 0);
    }
}

extern "C" void fn_80166EC4(u8* this_) {
    if (*(void**)(this_ + 0x26c) != 0) {
        ApproachClamped(this_ + 0x254, 0.0f, 1.0f, 10.0f);
        *(u8*)(*(u8**)(this_ + 0x26c) + 0xbb) = (u8)(s32)*(f32*)(this_ + 0x254);
    }
    if (fn_801F3D94(this_, 1) != 0 || fn_801F305C(this_)) {
        u8* c = *(u8**)(this_ + 0x26c);
        if (c != 0) {
            *(u32*)(c + 0xf4) |= 1;
            *(s32*)(c + 0x24) = 1;
            *(void**)(this_ + 0x26c) = 0;
        }
        Actor_ResolveTerrainCollision(this_, 0, 0);
        return;
    }
    if (*(s32*)(this_ + 0x234) > 0) *(s32*)(this_ + 0x234) -= 1;
    if (*(s32*)(this_ + 0x238) > 0) *(s32*)(this_ + 0x238) -= 1;
    if (*(s32*)(this_ + 0x23c) > 0) *(s32*)(this_ + 0x23c) -= 1;
    if (*(s32*)(this_ + 0x240) > 0) *(s32*)(this_ + 0x240) -= 1;
    ApproachClamped(this_ + 0x3c, *(f32*)(this_ + 0x260), 0.5f, 1.0f);
    ApproachClamped(this_ + 0x40, *(f32*)(this_ + 0x264), 0.5f, 1.0f);
    *(JGeometry::TVec3<f32>*)(this_ + 0xc) += *(JGeometry::TVec3<f32>*)(this_ + 0x3c);
    u8 r31 = 0;
    if (*(s32*)(this_ + 0x230) != 3) {
        if ((s32)(u16)getMapCellType(this_ + 0xc, *(s32*)(this_ + 4)) == 0xe) {
            Actor_PlaySound(this_, 0x4001a, 0);
            *(f32*)(this_ + 0x44) = 0.0f;
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x3c) = 0.0f;
            *(f32*)(this_ + 0x268) = 0.0f;
            *(f32*)(this_ + 0x264) = 0.0f;
            *(f32*)(this_ + 0x260) = 0.0f;
            *(s32*)(this_ + 0x230) = 3;
        } else {
            Actor_HitOverlappingPlayers(this_, -100, -1, 1);
            r31 = Actor_ResolveTerrainCollision(this_, 0, 0);
        }
    }
    switch (*(s32*)(this_ + 0x230)) {
    case 0: {
        u8* c = *(u8**)(this_ + 0x26c);
        if (c != 0) {
            *(u32*)(c + 0xf4) |= 1;
            *(s32*)(c + 0x24) = 1;
            *(void**)(this_ + 0x26c) = 0;
        }
        *(s32*)(this_ + 0x244) = (s32)(mozoRand01() * 5.99f);
        *(s32*)(this_ + 0x248) = 0;
        *(s32*)(this_ + 0x238) = (s32)(mozoRand01() * 20.0f) + 0x14;
        *(s32*)(this_ + 0x23c) = (s32)(mozoRand01() * 100.0f) + 0x64;
        *(s32*)(this_ + 0x230) = 1;
    }
    /* fall through */
    case 1:
        if (!(*(f32*)(this_ + 0x14) <= 0.0f)) goto L538;
        *(f32*)(this_ + 0x14) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
        if (*(s32*)(this_ + 0x238) == 0) {
            s32 i1 = (s32)(mozoRand01() * 65536.0f);
            *(f32*)(this_ + 0x260) = *(f32*)((u8*)sincosTable___5JMath + (((u16)i1 >> 2) & 0x3ff8));
            s32 i2 = (s32)(mozoRand01() * 65536.0f);
            *(f32*)(this_ + 0x264) = *(f32*)((u8*)sincosTable___5JMath + (((u16)i2 >> 2) & 0x3ff8) + 4);
            *(f32*)(this_ + 0x44) = 5.0f;
        } else {
            f32 zero = 0.0f;
            if (*(f32*)(this_ + 0x260) != zero || *(f32*)(this_ + 0x264) != zero) {
                Actor_PlaySound(this_, 0x40018, 0);
            }
            *(f32*)(this_ + 0x260) = 0.0f;
            *(f32*)(this_ + 0x264) = 0.0f;
            *(f32*)(this_ + 0x268) = 0.0f;
        }
        if (*(s32*)(this_ + 0x23c) == 0) {
            JGeometry::TVec3<f32> tmp = *(JGeometry::TVec3<f32>*)(this_ + 0xc);
            tmp.y -= 8.0f;
            *(void**)(this_ + 0x26c) = SpawnParticleEffect(*(s32*)(this_ + 4), &tmp, 0.3f, 0x170, 0, 1, 0, 0, 1);
            *(f32*)(this_ + 0x254) = 255.0f;
            Actor_PlaySound(this_, 0x40019, 0);
            *(s32*)(this_ + 0x244) = 0;
            *(s32*)(this_ + 0x248) = (s32)(mozoRand01() * 2.99f) + 1;
            *(f32*)(this_ + 0x260) = 0.0f;
            *(f32*)(this_ + 0x264) = 0.0f;
            *(f32*)(this_ + 0x268) = 0.0f;
            *(s32*)(this_ + 0x230) = 2;
            return;
        }
        goto L550;
    L538:
        *(f32*)(this_ + 0x44) -= 1.0f;
        *(s32*)(this_ + 0x238) = 0x14;
    L550:
        if (r31 != 0) {
            *(f32*)(this_ + 0x260) *= -1.0f;
            *(f32*)(this_ + 0x264) *= -1.0f;
        }
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = lbl_804A0650[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x250) = lbl_804A0638[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x244) += 1;
            if (*(s32*)(this_ + 0x244) > 5) *(s32*)(this_ + 0x244) = 0;
        }
        break;
    case 2:
        if (*(f32*)(this_ + 0x14) <= 0.0f) {
            *(f32*)(this_ + 0x44) = 0.0f;
        } else {
            *(f32*)(this_ + 0x44) -= 1.0f;
        }
        if (*(s32*)(this_ + 0x234) == 0) {
            *(s32*)(this_ + 0x234) = 4;
            *(s32*)(this_ + 0x250) = lbl_804A0638[*(s32*)(this_ + 0x244)];
            *(s32*)(this_ + 0x244) += 1;
            if (*(s32*)(this_ + 0x244) > 5) {
                *(s32*)(this_ + 0x244) = 0;
                *(s32*)(this_ + 0x248) -= 1;
                if (*(s32*)(this_ + 0x248) <= 0) *(s32*)(this_ + 0x230) = 0;
            }
        }
        break;
    case 3:
        *(f32*)(this_ + 0x25c) += 0.1f;
        *(f32*)(this_ + 0x258) -= 0.02f;
        if (*(f32*)(this_ + 0x258) < 0.1f) {
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x2a9, -1, 1, 0, 0, 1);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, 1.0f, 0x2aa, -1, 0, 0, 0, 1);
            Actor_PlaySound(this_, 0x5005f, 0);
            detach__5ActorFv(this_);
        }
        break;
    }
}

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern "C" void ReleaseEmitter(void* handle);
extern void* lbl_804A0668[];

// MOZO init (vtable slot 1)
extern "C" void fn_801675E0(char* this_) {
    *(f32*)(this_ + 0x60) = -8.0f;
    *(f32*)(this_ + 0x64) = -8.0f;
    *(f32*)(this_ + 0x68) = 8.0f;
    *(f32*)(this_ + 0x6c) = 8.0f;
    *(f32*)(this_ + 0x80) = -8.0f;
    *(f32*)(this_ + 0x84) = -8.0f;
    *(f32*)(this_ + 0x88) = 8.0f;
    *(f32*)(this_ + 0x8c) = 8.0f;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x108) = 4;
    *(s32*)(this_ + 0x250) = 0;
    *(f32*)(this_ + 0x25c) = 0.0f;
    *(f32*)(this_ + 0x258) = 1.0f;
    *(f32*)(this_ + 0x260) = 0.0f;
    *(f32*)(this_ + 0x264) = 0.0f;
    *(f32*)(this_ + 0x268) = 0.0f;
    *(f32*)(this_ + 0x3c) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x44) = 0.0f;
    *(f32*)(this_ + 0x254) = 255.0f;
    *(void**)(this_ + 0x26c) = 0;
    *(u32*)(this_ + 0xb0) = 0x11101;
    *(s32*)(this_ + 0x230) = 0;
}

struct MozoChild { u8 pad[0x24]; s32 dead; u8 pad2[0xf4 - 0x28]; u32 flags; };

// MOZO: release linked child actor
extern "C" void fn_8016767C(char* this_) {
    MozoChild* c = *(MozoChild**)(this_ + 0x26c);
    if (c != 0) {
        c->flags |= 1;
        c->dead = 1;
        *(MozoChild**)(this_ + 0x26c) = 0;
    }
}

// MOZO destructor
extern "C" void* fn_801676A8(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A0668;
        ReleaseEmitter(*(void**)(this_ + 0x26c));
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

// Initialize the nine shared JAS memory pools once and register their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
