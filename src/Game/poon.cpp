// Poon actor ("Poon" actor id, mixed case in the table). TU 80167938-801688AC.
// Functions: dtor, draw (slot 6, TODO), update (slot 3, TODO), init (slot 1).
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"
#include "std/math.h"

extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* this_);
extern void* lbl_804A06C0[];

// Poon destructor
extern "C" void* fn_80167938(char* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_804A06C0;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}


struct PoonDrawParam {
    PoonDrawParam() : m40(-1), m44(-1) {
        for (u8 i = 0; i < 16; i++) {
            mIdx[i] = i;
        }
    }
    void reset() {
        m40 = -1;
        m44 = 0;
        mMtx = NULL;
        m4C = 0;
        m4D = 0;
        m4E = 0;
        m4F = 1;
        m50 = 1;
        m51 = 0;
        m52 = 0;
        m53 = 0;
        m54 = 0;
        m55 = 0;
        m56 = 1;
        m58 = 3;
        m5C = 1;
        m5D = 0;
        m5E = 0;
        m60 = -1;
        m64 = 0;
        m68 = 2;
    }
    u8 mIdx[16];
    s32 m40;
    s32 m44;
    f32 (*mMtx)[4];
    u8 m4C, m4D, m4E, m4F, m50, m51, m52, m53, m54, m55, m56;
    s32 m58;
    u8 m5C, m5D, m5E;
    s32 m60;
    s32 m64;
    s32 m68;
};

struct PoonResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};

extern "C" double sin(double);
extern "C" double cos(double);
extern char* gGameContext;
extern char* gGraphicsMgr;
extern const char sEnemyGcSobFile[];
extern "C" void Map_DrawSpriteFrame(void* map, void* pos, void* res, s32 id, PoonDrawParam* prm, f32 a, f32 b);
extern "C" void Actor_DrawSprite(void* actor, const char* file, s32 idx, s32 a, s32 b, f32 sx, f32 sy);

static inline f32 poonSin(f32 x) { return sin(x); }
static inline f32 poonCos(f32 x) { return cos(x); }
static inline void poonRotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = poonSin(ax);
    f32 sy = poonSin(ay);
    f32 sz = poonSin(az);
    cx = poonCos(ax);
    f32 cy = poonCos(ay);
    f32 cz = poonCos(az);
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

#pragma opt_strength_reduction off
// Draws the Poon's sprite (frame 0x92 + its frame at +0x250) from enemy_gc_sob.bin. In
// state 2 it is drawn through a matrix that turns it about y (+0x258) and scales it
// (+0x254), and only on the TV; otherwise as a plain sprite.
extern "C" void Poon_Draw(char* poon) {
    if (*(s32*)(poon + 0x230) == 2) {
        PoonDrawParam prm;
        f32 mtx[3][4];
        prm.reset();
        f32 zero = 0.0f;
        mtx[0][3] = zero;
        mtx[1][3] = zero;
        mtx[2][3] = zero;
        prm.mMtx = mtx;
        f32 angle = *(f32*)(poon + 0x258);
        f32 scale = *(f32*)(poon + 0x254);
        poonRotMtx(mtx, zero, angle, zero, scale);
        prm.mMtx = mtx;
        s32 frame = *(s32*)(poon + 0x250) + 0x92;
        // rooms 0-7 are on the TV
        if (*(s32*)(poon + 0x4) < 8) {
            void* sprites = (*(PoonResMgr**)(gGameContext + GAME_UI_ARCHIVE))->get('SOB ', sEnemyGcSobFile);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), poon + 0xc, sprites, frame, &prm, 1.0f, 1.0f);
        }
    } else {
        Actor_DrawSprite(poon, sEnemyGcSobFile, *(s32*)(poon + 0x250) + 0x92, 0, 0, 1.0f, 1.0f);
    }
}
#pragma opt_strength_reduction reset
extern "C" u8 sincosTable___5JMath[];
extern "C" u16 getMapCellType(void* p, s32 room);
extern "C" u8 fn_802DE9A0(void);
extern "C" s32 fn_801F3D94(char* this_, s32 a);
extern "C" u8 fn_801F2DB4(char* this_, u32 a, u32 b, s32 c);
extern "C" void Actor_ResolveTerrainCollision(char* this_, s32 a, s32 b);
extern "C" s32 Actor_FindOverlappingPlayer(char* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" void ApproachClamped(void* p, f32 a, f32 b, f32 c);
extern "C" void Actor_FindNearestPlayer(char* this_, s32 h, s16* a, s32* b, f32* c, s32 d, s32 e, s32 f);
extern "C" u8 Actor_HitOverlappingPlayers(char* this_, s32 a, s32 b, s32 c);
extern "C" u8 fn_80237948(s32 a, void* v);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* a, s32 b);
extern "C" void Actor_PlaySound(char* this_, s32 a, s32 b);
extern "C" void SpawnParticleEffect(s32 a, void* b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern "C" void detach__5ActorFv(void* this_);
extern "C" double sqrt(double);

static inline f32 poonSinAt(s16 angle) {
    return ((const f32*)JMath::sincosTable_.mTable)[((u16)angle >> 5) * 2];
}
static inline f32 poonCosAt(s16 angle) {
    return ((const f32*)JMath::sincosTable_.mTable)[((u16)angle >> 5) * 2 + 1];
}

static inline void poonGetCenter(const JGeometry::TBox2f* box, JGeometry::TVec2f* point, const f32 half = 0.5f) {
    point->x = half * (box->i.x - box->f.x) + box->f.x;
    point->y = half * (box->i.y - box->f.y) + box->f.y;
}
// A random turn of up to an eighth of a circle either way.
static inline f32 poonRandom() {
    return ((JMARandFast*)(gGameContext + GAME_RNG_SEED))->get_ufloat_1();
}
static inline s32 poonRandomTurn() {
    return (s32)(4096.0f - 8192.0f * poonRandom());
}
extern "C" void fn_80167C94(char* poon) {
    s32 i;
    s32 handle;
    u16 angle = 0;
    s32 direction = 0;
    f32 distance = 0.0f;

    if (*(s32*)(poon + 0x230) != 2) {
        if (*(s32*)(poon + 0x23c) != 0) {
            *(f32*)(poon + 0x260) = *(f32*)(poon + 0xc);
            *(f32*)(poon + 0x264) = *(f32*)(poon + 0x10);
            *(f32*)(poon + 0x268) = *(f32*)(poon + 0x14);
            *(f32*)(poon + 0x260) = (f32)((s32)*(f32*)(poon + 0x260) & 0xfff8);
            *(f32*)(poon + 0x264) = (f32)((s32)*(f32*)(poon + 0x264) & 0xfff8);
            *(f32*)(poon + 0x260) += -16.0f * poonSinAt(*(s32*)(poon + 0x24c));
            *(f32*)(poon + 0x264) += -16.0f * poonCosAt(*(s32*)(poon + 0x24c));
            s32 cell = getMapCellType(poon + 0x260, *(s32*)(poon + 4));
            if (cell == 2 || cell == 3 || cell == 0xe) {
                if (fn_802DE9A0() == 1 && cell == 0xe) {
                    *(u8*)(poon + 0x25c) = 1;
                }
                *(s32*)(poon + 0xd8) = 0;
                *(s32*)(poon + 0xdc) = 0;
                *(f32*)(poon + 0x44) = 0.0f;
                *(f32*)(poon + 0x40) = 0.0f;
                *(f32*)(poon + 0x3c) = 0.0f;
                *(f32*)(poon + 0x274) = 0.0f;
                *(f32*)(poon + 0x270) = 0.0f;
                *(f32*)(poon + 0x26c) = 0.0f;
                *(f32*)(poon + 0x258) = 0.0f;
                *(s32*)(poon + 0x234) = 0;
                *(s32*)(poon + 0x238) = 30;
                *(s32*)(poon + 0x230) = 2;
            }
        }
        if (fn_801F3D94(poon, 1) != 0 || fn_801F2DB4(poon, 'NULL', 'NULL', 0)) {
            *(s32*)(poon + 0x23c) = 20;
            Actor_ResolveTerrainCollision(poon, 0, 0);
            return;
        }
        ApproachClamped(poon + 0x3c, *(f32*)(poon + 0x26c), 0.1f, *(f32*)(poon + 0x278));
        ApproachClamped(poon + 0x40, *(f32*)(poon + 0x270), 0.1f, *(f32*)(poon + 0x27c));
        ((JGeometry::TVec3f*)(poon + 0xc))->add(*(JGeometry::TVec3f*)(poon + 0x3c));
        Actor_FindNearestPlayer(poon, *(s32*)(poon + 0x198), (s16*)&angle, &direction, &distance, 0, 0, 0);
        if (Actor_HitOverlappingPlayers(poon, -100, -1, 1) && *(s32*)(poon + 0x230) == 0) {
            *(f32*)(poon + 0x3c) = -2.0f * poonSinAt(angle);
            *(f32*)(poon + 0x40) = -2.0f * poonCosAt(angle);
            *(f32*)(poon + 0x26c) = 0.0f;
            *(f32*)(poon + 0x270) = 0.0f;
            *(f32*)(poon + 0x274) = 0.0f;
            *(s32*)(poon + 0x248) = 0;
            *(s32*)(poon + 0x230) = 1;
        }
        Actor_ResolveTerrainCollision(poon, 0, 0);
    }

    for (i = 0; i < 4; i++) {
        if (*(s32*)(poon + i * 4 + 0x234) > 0) {
            (*(s32*)(poon + i * 4 + 0x234))--;
        }
    }

    switch (*(s32*)(poon + 0x230)) {
    case 0: {
        if (*(s32*)(poon + 0x238) == 0) {
            *(f32*)(poon + 0x26c) = 0.5f * poonSinAt(angle);
            *(f32*)(poon + 0x270) = 0.5f * poonCosAt(angle);
            if (direction < 0) {
                *(f32*)(poon + 0x274) = 0.0f;
                *(f32*)(poon + 0x270) = 0.0f;
                *(f32*)(poon + 0x26c) = 0.0f;
            }
            *(s32*)(poon + 0x238) = 30;
        }
        handle = *(s32*)(poon + 0x9c);
        void* other;
        if (handle >= 0 && (other = ActorPool_GetByHandle(GetActorPool(), handle)) != 0) {
            f32 toOther = JMath::atanTable_.atan2_(*(f32*)((char*)other + 0xc) - *(f32*)(poon + 0xc), *(f32*)((char*)other + 0x10) - *(f32*)(poon + 0x10));
            toOther *= 10430.378f;
            angle = toOther;
            *(f32*)(poon + 0x3c) = -2.0f * poonSinAt(angle);
            *(f32*)(poon + 0x40) = -2.0f * poonCosAt(angle);
            *(f32*)(poon + 0x274) = 0.0f;
            *(f32*)(poon + 0x270) = 0.0f;
            *(f32*)(poon + 0x26c) = 0.0f;
            *(s32*)(poon + 0x248) = 0;
            if (*(s32*)(poon + 0x240) == 0) {
                Actor_PlaySound(poon, 0x400d4, 0);
                *(s32*)(poon + 0x240) = 8;
            }
            *(s32*)(poon + 0x230) = 1;
        } else {
            for (i = 0; i < 4; i++) {
                s32 player = Actor_FindOverlappingPlayer(poon, 0, 0, 1, i);
                if (player >= 0) {
                    JGeometry::TVec3f pos(*(JGeometry::TVec3f*)(poon + 0xc));
                    JGeometry::TVec2f center;
                    JGeometry::TBox2f box;
                    box.set(*(JGeometry::TBox2f*)(poon + 0x60));
                    box.addPos(pos.x, pos.y);
                    poonGetCenter(&box, &center);
                    if (fn_80237948(player, &center) && *(s32*)(poon + 0x240) == 0) {
                        ((void (*)(s32,void*,s32,s32,s32,s32,s32,s32,f32))SpawnParticleEffect)(*(s32*)(poon + 4), poon + 0xc, 0x117, 0, 1, 0, 0, 1, 1.0f);
                        ((void (*)(s32,void*,s32,s32,s32,s32,s32,s32,f32))SpawnParticleEffect)(*(s32*)(poon + 4), poon + 0xc, 0x118, 0, 1, 0, 0, 1, 1.0f);
                        Actor_PlaySound(poon, 0x400d4, 0);
                        *(s32*)(poon + 0x240) = 8;
                    }
                    angle += poonRandomTurn();
                    *(f32*)(poon + 0x3c) = -6.0f * poonSinAt(angle);
                    *(f32*)(poon + 0x40) = -6.0f * poonCosAt(angle);
                    *(f32*)(poon + 0x26c) = 0.0f;
                    *(f32*)(poon + 0x270) = 0.0f;
                    *(f32*)(poon + 0x274) = 0.0f;
                    *(s32*)(poon + 0x248) = player + 1;
                    *(s32*)(poon + 0x24c) = angle;
                    *(s32*)(poon + 0x230) = 1;
                }
            }
        }
        break;
    }
    case 1:
        if (*(s32*)(poon + 0x248) != 0) {
            *(s32*)(poon + 0x23c) = 10;
        }
        if (*(f32*)(poon + 0x3c) < 0.2f && *(f32*)(poon + 0x40) < 0.2f) {
            *(s32*)(poon + 0x230) = 0;
        }
        break;
    case 2: {
        ApproachClamped(poon + 0xc, *(f32*)(poon + 0x260), 0.2f, 1.0f);
        ApproachClamped(poon + 0x10, *(f32*)(poon + 0x264), 0.2f, 1.0f);
        f32 dx = *(f32*)(poon + 0xc) - *(f32*)(poon + 0x260);
        f32 dy = *(f32*)(poon + 0x10) - *(f32*)(poon + 0x264);
        if (*(s32*)(poon + 0x238) == 0 && std::sqrtf(dx * dx + dy * dy) < 2.0f) {
            if (*(s32*)(poon + 0x250) != 3) {
                Actor_PlaySound(poon, 0x4001a, 0);
            }
            *(s32*)(poon + 0x250) = 3;
            *(f32*)(poon + 0x258) += 0.1f;
            *(f32*)(poon + 0x254) -= 0.02f;
            if (*(f32*)(poon + 0x254) < 0.1f) {
                if (*(u8*)(poon + 0x25c) == 1) {
                    ((void (*)(s32,void*,s32,s32,s32,s32,s32,s32,f32))SpawnParticleEffect)(*(s32*)(poon + 4), poon + 0xc, 0x2a9, -1, 1, 0, 0, 1, 1.0f);
                    ((void (*)(s32,void*,s32,s32,s32,s32,s32,s32,f32))SpawnParticleEffect)(*(s32*)(poon + 4), poon + 0xc, 0x2aa, -1, 0, 0, 0, 1, 1.0f);
                    Actor_PlaySound(poon, 0x5005f, 0);
                }
                detach__5ActorFv(poon);
            }
            break;
        }
        if (*(s32*)(poon + 0x234) == 0) {
            *(s32*)(poon + 0x234) = 3;
            *(s32*)(poon + 0x250) += 1;
            if (*(s32*)(poon + 0x250) > 2) {
                *(s32*)(poon + 0x250) = 0;
            }
        }
        break;
    }
    }

    if (*(s32*)(poon + 0x230) != 2 && *(s32*)(poon + 0x234) == 0) {
        *(s32*)(poon + 0x234) = 6;
        *(s32*)(poon + 0x250) += 1;
        if (*(s32*)(poon + 0x250) > 2) {
            *(s32*)(poon + 0x250) = 0;
        }
    }
}
#pragma opt_strength_reduction reset
#pragma peephole reset
struct PoonVec { f32 x, y, z; };

// Poon init (vtable slot 1)
extern "C" void fn_801685C8(char* this_) {
    *(f32*)(this_ + 0x60) = -6.0f;
    *(f32*)(this_ + 0x64) = -6.0f;
    *(f32*)(this_ + 0x68) = 6.0f;
    *(f32*)(this_ + 0x6c) = 6.0f;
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
    *(s32*)(this_ + 0x250) = 0;
    *(f32*)(this_ + 0x278) = 0.2f;
    *(f32*)(this_ + 0x27c) = 0.2f;
    *(f32*)(this_ + 0x280) = 0.2f;
    *(f32*)(this_ + 0x26c) = 0.0f;
    *(f32*)(this_ + 0x270) = 0.0f;
    *(f32*)(this_ + 0x274) = 0.0f;
    *(f32*)(this_ + 0x3c) = 0.0f;
    *(f32*)(this_ + 0x40) = 0.0f;
    *(f32*)(this_ + 0x44) = 0.0f;
    *(u8*)(this_ + 0x25c) = 0;
    *(f32*)(this_ + 0x254) = 1.0f;
    ((PoonVec*)(this_ + 0x260))->x = ((PoonVec*)(this_ + 0xc))->x;
    ((PoonVec*)(this_ + 0x260))->y = ((PoonVec*)(this_ + 0xc))->y;
    ((PoonVec*)(this_ + 0x260))->z = ((PoonVec*)(this_ + 0xc))->z;
    *(u32*)(this_ + 0xb0) = 0x11101;
    *(s32*)(this_ + 0xb8) = 1;
    *(s32*)(this_ + 0x230) = 0;
}

// MWCC emits __sinit_poon_cpp here to initialize each of the nine shared JAS pools
// and register its destructor only if another translation unit has not done so.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
