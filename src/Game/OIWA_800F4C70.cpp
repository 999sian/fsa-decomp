// OIWA_800F4C70: .text 0x800F4C70-0x800F6820 (actor OIWA)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Vec.h"
#include "JSystem/JMath/JMath.h"
#include "Game/ItemBase.h"
#include "JSystem/JGeometry/Box.h"

// ---- from Game/fn_800F659C_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049C4C0[];

extern "C" void* fn_800F659C(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049C4C0;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

extern "C" u32 getMapCellType(void* p);
extern "C" u8 Tile_IsBlockedAt(void* a, void* b, u32 c);

extern "C" u8 fn_800F51D8(void* this_, s32 a, void* b) {
    struct H {
        static inline u8 check(u32 r, void* p) {
            s32 kind = ((u16 (*)(void*, u32))getMapCellType)(p, r);
            if (kind == 3 || kind == 14 || kind == 2) {
                return 0;
            }
            return Tile_IsBlockedAt(p, (void*)r, 0);
        }
    };
    return H::check(a, b);
}

struct OiwaRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - 1.0f;
    }
};
struct OiwaGame { u8 pad[GAME_RNG_SEED]; OiwaRandom rnd; };
extern OiwaGame* gGameContext;
static inline f32 oiwaRand() {
    OiwaGame* game = gGameContext;
    union { f32 f; u32 s; } out;
    game->rnd.seed = game->rnd.seed * 0x19660d + 0x3c6ef35f;
    out.s = (game->rnd.seed >> 9) | 0x3f800000;
    return out.f - 1.0f;
}

static inline void oiwaSetBox(char* this_, f32 lo, f32 hi) {
    *(f32*)(this_ + 0x60) = lo;
    *(f32*)(this_ + 0x64) = lo;
    *(f32*)(this_ + 0x68) = hi;
    *(f32*)(this_ + 0x6c) = hi;
    *(f32*)(this_ + 0x80) = lo;
    *(f32*)(this_ + 0x84) = lo;
    *(f32*)(this_ + 0x88) = hi;
    *(f32*)(this_ + 0x8c) = hi;
}

#pragma opt_propagation on
extern "C" void Oiwa_Init(char* rock) {
    // Set collision bounds and initial motion for each boulder variant.
    enum {
        kind = 0x230, frameTimer = 0x231, frame = 0x23C,
        state = 0x240, textureIndex = 0x240, spinAngle = 0x244, spinSpeed = 0x248,
        drawX = 0x254, drawY = 0x258, drawZ = 0x25C,
        height = 0x14, velocityX = 0x3C, velocityY = 0x40, velocityZ = 0x44, spawnParam = 0x90
    };

    *(s32*)(rock + frame) = 0;
    *(u8*)(rock + frameTimer) = 0;
    *(s32*)(rock + 0x238) = 0;
    *(s32*)(rock + state) = 0;
    *(s8*)(rock + 0x232) = -1;
    *(f32*)(rock + drawX) = 0.0f;
    *(f32*)(rock + drawY) = 0.0f;
    *(f32*)(rock + drawZ) = 0.0f;
    *(u8*)(rock + kind) = *(u32*)(rock + spawnParam);
    *(s32*)(rock + 0x250) = 0;
    *(s32*)(rock + 0x24c) = 0;
    *(s32*)(rock + spinSpeed) = 0;
    *(s32*)(rock + spinAngle) = 0;
    switch (*(u8*)(rock + kind)) {
    case 0:
    case 4:
        oiwaSetBox(rock, -16.0f, 16.0f);
        *(f32*)(rock + velocityX) = 0.0f;
        *(f32*)(rock + velocityY) = 0.5f + oiwaRand();
        *(f32*)(rock + velocityZ) = 1.0f;
        break;
    case 1:
        oiwaSetBox(rock, -10.0f, 10.0f);
        break;
    case 2:
        oiwaSetBox(rock, -6.0f, 6.0f);
        *(f32*)(rock + height) = 1.0f;
        break;
    case 3:
        oiwaSetBox(rock, -16.0f, 16.0f);
        *(f32*)(rock + velocityX) = 0.0f;
        *(f32*)(rock + velocityY) = 0.0f;
        *(f32*)(rock + velocityZ) = 0.0f;
        break;
    case 5:
        oiwaSetBox(rock, -16.0f, 16.0f);
        *(s32*)(rock + textureIndex) = (s32)(5.0f * oiwaRand());
        *(s32*)(rock + spinAngle) = 0;
        *(s32*)(rock + spinSpeed) = 0x300 - (s32)(1536.0f * oiwaRand());
        *(f32*)(rock + velocityX) = 0.0f;
        *(f32*)(rock + velocityY) = 0.0f;
        *(f32*)(rock + velocityZ) = 0.0f;
        break;
    }
}
extern "C" void Oiwa_UpdateBouncing(char* this_);
extern "C" void fn_800F555C(char* this_);
extern "C" u8 Actor_HitOverlappingPlayers(void* this_, u32 a, s32 b, u32 c);
extern "C" void Actor_PlaySound(void* actor, u32 msg, s32 arg);
extern "C" void* SpawnParticleEffect(u32 id, void* pos, u32 kind, s32 a, u32 b, u32 c, u32 d, u32 e, f32 scale);
extern "C" void* GetAreaManager(void);
extern "C" void AreaManager_ShakeRoom(void* mgr, u32 room, s32 b, f32 x, f32 y);

#define OIWA_POS(p) (*(JGeometry::TVec3<f32>*)((p) + 0xc))
static inline bool oiwaIsZero(const JGeometry::TVec3<f32>& v) {
    f32 z = 0.0f;
    return v.x == z && v.y == z && v.z == z;
}
#define OIWA_VEL(p) (*(JGeometry::TVec3<f32>*)((p) + 0x3c))

// Per-frame update of a boulder (OIWA), by its kind at +0x230: kinds 0 and 4 bounce,
// 1 is a rock falling until it lands (dust, sound, screen shake), 2 a small falling
// fragment, 3 has its own update, and 5 a spinning rock falling slowly. A rock that
// reaches the ground (height +0x14 <= 0) deactivates itself.
extern "C" void Oiwa_Update(char* rock) {
    switch (*(u8*)(rock + 0x230)) {
    case 0:
    case 4:
        Oiwa_UpdateBouncing(rock);
        break;
    case 1:
        f32 zero = 0.0f;
        if (*(f32*)(rock + 0x3c) != zero || *(f32*)(rock + 0x40) != zero || *(f32*)(rock + 0x44) != zero) {
            Actor_HitOverlappingPlayers(rock, 2, -1, 6);
            *(f32*)(rock + 0x44) = *(f32*)(rock + 0x44) - 0.2f; // gravity
        } else {
            *(s32*)(rock + 0x23c) = 0;
        }
        OIWA_POS(rock) += OIWA_VEL(rock);
        if (*(f32*)(rock + 0x14) <= 0.0f) {
            Actor_PlaySound(rock, 0x30075, 0);
            SpawnParticleEffect(*(u32*)(rock + 4), rock + 0xc, 0x76, 0, 0, 0, 0, 1, 0.8f);
            SpawnParticleEffect(*(u32*)(rock + 4), rock + 0xc, 0x77, 0, 0, 0, 0, 1, 0.8f);
            AreaManager_ShakeRoom(GetAreaManager(), *(u32*)(rock + 4), 0, 4.0f, 0.0f);
            *(u8*)(rock + 0x11c) = 0;
        }
        break;
    case 2:
        Actor_HitOverlappingPlayers(rock, 1, -1, 1);
        *(f32*)(rock + 0x44) = *(f32*)(rock + 0x44) - 0.2f;
        OIWA_POS(rock) += OIWA_VEL(rock);
        if (*(f32*)(rock + 0x14) <= 0.0f) {
            SpawnParticleEffect(*(u32*)(rock + 4), rock + 0xc, 0x76, 0, 0, 0, 0, 1, 0.2f);
            SpawnParticleEffect(*(u32*)(rock + 4), rock + 0xc, 0x77, 0, 0, 0, 0, 1, 0.2f);
            *(u8*)(rock + 0x11c) = 0;
        }
        break;
    case 3:
        fn_800F555C(rock);
        break;
    case 5:
        *(f32*)(rock + 0x44) = *(f32*)(rock + 0x44) - 0.03f;
        *(s32*)(rock + 0x244) = *(s32*)(rock + 0x244) + *(s32*)(rock + 0x248); // spin angle += spin speed
        OIWA_POS(rock) += OIWA_VEL(rock);
        if (*(f32*)(rock + 0x14) <= 0.0f) {
            f32 dustScale = 1.0f;
            if (*(s32*)(rock + 0x240) > 1) {
                dustScale = 0.5f;
            }
            Actor_PlaySound(rock, 0x3005a, 0);
            SpawnParticleEffect(*(u32*)(rock + 4), rock + 0xc, 0x497, 0, 0, 0, 0, 1, dustScale);
            SpawnParticleEffect(*(u32*)(rock + 4), rock + 0xc, 0x498, 0, 0, 0, 0, 1, dustScale);
            *(u8*)(rock + 0x11c) = 0;
        }
        break;
    }
}

class OiwaActor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10(s32 a, s32 b);
    virtual u8 v11();
};
extern "C" s32 GetPlayerRoom(s32 player);
extern "C" void Players_GetCollisionProbePosition(s32 player, s32 idx, JGeometry::TVec3<f32>* out);
extern "C" void Players_MarkPlatformContact(s32 player);
extern "C" s32 fn_801F2718(void* actor, u32 type);
extern "C" void* GetActorPool(void);
extern "C" void* ActorPool_GetByHandle(void* mgr, s32 id);
extern "C" s32 fn_801F778C(void* mgr, u32 type, void* pos, s32 a);

extern const f32 lbl_8053BE94;
extern const f32 lbl_8053BF00;

// The four tiles around a boulder that decide where it lands.
static const f32 sOiwaTileOffsets[4][2] = {
    { -8.0f, -8.0f },
    { 8.0f, -8.0f },
    { -8.0f, 8.0f },
    { 8.0f, 8.0f },
};

// Is a player's ball inside the box?
static inline u8 oiwaBallInBox(s32 i, s32 j, JGeometry::TVec3<f32>& pt, f32 x0, f32 y0, f32 x1, f32 y1) {
    Players_GetCollisionProbePosition(i, j, &pt);
    u8 in = 0;
    f32 px, py;
    if ((px = pt.x) >= x0 && (py = pt.y) >= y0 && px < x1 && py < y1) {
        in = 1;
    }
    return in;
}

// Screen area of a room: TV rooms first, then the GBA ones.
static inline f32* oiwaRoomArea(u8* mgr, const s32& room) {
    f32* r;
    if (room < 8) {
        r = (f32*)(mgr + 0xcc);
    } else {
        r = (f32*)(mgr + 0xdc);
    }
    return r;
}

#pragma inline_max_size(4000)
#pragma inline_max_total_size(20000)
// A bouncing boulder (variants 0 and 4): hops left or right, pushed away from other boulders;
// variant 4 drops into a hole tile it lands on and plugs it, shaking until it sinks and crushing
// the players' balls that touch it. It vanishes once it falls below its room's screen area.
static inline void oiwaUpdate(char* this_) {
    JGeometry::TVec3<f32> tilePos;
    JGeometry::TVec3<f32> ballPos;
    JGeometry::TVec3<f32> delta;
    s32 otherId;
    s32 i;
    const f32* off;
    s32 mapRoom;
    s32 plugId;
    s32 room;
    JGeometry::TVec3<f32>* tile;
    s32 j;
    if (*(s32*)(this_ + 0x240) != 0) {
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
        if (*(s32*)(this_ + 0x240) != 2 && *(s32*)(this_ + 0x244) >= 120) {
            *(f32*)(this_ + 0xc) = 0.8f * JMASSin((*(s32*)(this_ + 0x244) & 3) << 14) + *(f32*)(this_ + 0xc);
        }
        if (*(s32*)(this_ + 0x244) >= 180) {
            ((OiwaActor*)this_)->v10(0xff, 0);
            *(s32*)(this_ + 0x240) = 2;
            *(s32*)(this_ + 0x248) = *(s32*)(this_ + 0x248) + 1;
            if (*(s32*)(this_ + 0x248) == 60) {
                *(u8*)(this_ + 0x11c) = 0;
            }
        } else {
            for (i = 0; i < 4; i++) {
                room = *(s32*)(this_ + 4);
                s32 r = GetPlayerRoom(i);
                if (r == room) {
                    f32 y1, x1, y0, x0;
                    x0 = *(f32*)(this_ + 0x60);
                    y0 = *(f32*)(this_ + 0x64);
                    x1 = *(f32*)(this_ + 0x68);
                    y1 = *(f32*)(this_ + 0x6c);
                    x0 += *(f32*)(this_ + 0xc);
                    y0 += *(f32*)(this_ + 0x10);
                    x1 += *(f32*)(this_ + 0xc);
                    y1 += *(f32*)(this_ + 0x10);
                    for (j = 0; j < 8; j++) {
                        if (oiwaBallInBox(i, j, ballPos, x0, y0, x1, y1)) {
                            Players_MarkPlatformContact(i);
                            break;
                        }
                    }
                }
            }
        }
        return;
    }
    *(u8*)(this_ + 0x231) = *(u8*)(this_ + 0x231) + 1;
    if (*(u8*)(this_ + 0x231) == 10) {
        *(s32*)(this_ + 0x23c) = *(s32*)(this_ + 0x23c) + 1;
        *(u8*)(this_ + 0x231) = 0;
    }
    *(s32*)(this_ + 0x23c) = *(s32*)(this_ + 0x23c) & 3;
    Actor_HitOverlappingPlayers(this_, 2, -1, 6);
    otherId = fn_801F2718(this_, 'OIWA');
    if (otherId != -1) {
        char* other = (char*)ActorPool_GetByHandle(GetActorPool(), otherId);
        delta.sub(OIWA_POS(this_), OIWA_POS(other));
        if (delta.x > 0.0f) {
            *(f32*)(this_ + 0x3c) = 0.5f;
        } else {
            *(f32*)(this_ + 0x3c) = -0.5f;
        }
    }
    *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - 0.04f;
    OIWA_POS(this_) += OIWA_VEL(this_);
    if (*(f32*)(this_ + 0x14) <= 0.0f) {
        if (gGameContext->rnd.get_ufloat_1() < 0.5) {
            *(f32*)(this_ + 0x3c) = 0.5f;
        } else {
            *(f32*)(this_ + 0x3c) = -0.5f;
        }
        *(f32*)(this_ + 0x14) = 0.0f;
        *(f32*)(this_ + 0x44) = 1.0f;
        Actor_PlaySound(this_, 0x30028, 0);
        char* eff = (char*)SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x3cf, 1, 0, 0, 0, 1, 1.2f);
        if (eff != 0) {
            *(f32*)(eff + 0x3c) = 0.0f;
        }
        if (*(u8*)(this_ + 0x230) == 4) {
            tile = &tilePos;
            off = sOiwaTileOffsets[0];
            for (j = 0; j < 4; j++, off += 2) {
                *tile = OIWA_POS(this_);
                tile->x = tile->x + off[0];
                tile->y = tile->y + off[1];
                s32 t = (u16)((u32(*)(void*, u32))getMapCellType)(tile, *(u32*)(this_ + 4));
                if ((t == 3 || t == 0xe || t == 2) && !((OiwaActor*)this_)->v11()) {
                    AreaManager_ShakeRoom(GetAreaManager(), *(u32*)(this_ + 4), 0, 4.0f, 0.0f);
                    SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x76, 0, 0, 0, 0, 1, 0.8f);
                    *(s32*)(this_ + 0x240) = 1;
                    ((OiwaActor*)this_)->v10(0xff, 1);
                    Actor_PlaySound(this_, 0x4002c, 0);
                    plugId = fn_801F778C(GetActorPool(), 'BTIN', this_ + 0xc, 0);
                    char* b = (char*)ActorPool_GetByHandle(GetActorPool(), plugId);
                    OIWA_POS(this_) = OIWA_POS(b);
                    *(f32*)(this_ + 0x14) = lbl_8053BE94;
                    *(f32*)(this_ + 0x10) = *(f32*)(this_ + 0x10) + lbl_8053BF00;
                }
            }
        }
    }
    mapRoom = *(s32*)(this_ + 4);
    if (50.0f + oiwaRoomArea((u8*)GetAreaManager(), mapRoom)[3] < *(f32*)(this_ + 0x10)) {
        *(u8*)(this_ + 0x11c) = 0;
    }
}

#pragma opt_lifetimes off
// Update for the bouncing boulder variants (0 and 4); the logic is in oiwaUpdate.
extern "C" void Oiwa_UpdateBouncing(char* rock) {
    oiwaUpdate(rock);
}
#pragma opt_lifetimes reset
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" void Actor_DrawSprite(void* actor, const char* res, u32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Actor_DrawSobSprite(void* actor, const char* res, u32 id, DrawRec* rec, s32 p5, u32 p6, u32 p7, f32 a, f32 b);
extern "C" void Actor_DrawTexture(void* actor, void* tex, DrawRec* rec, s32 p, f32 a, f32 b, f32 c);
extern "C" void* Archive10_GetResource(u32 type, const char* name);
extern const char lbl_804636E8[];
extern const char lbl_804636FC[];
extern const char* lbl_8049C458[];

static inline void oiwaScaleMtx(f32 (*m)[4], f32 s) {
    m[0][0] = s;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = s;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = s;
}

extern "C" void fn_800F4C70(char* rock) {
    // Draw the rock as an offset sprite or a rotating texture for variant 5.
    DrawRec draw;
    f32 transform[3][4];
    s32 shadowMode;
    draw.b1c = 1;
    draw.b1f = 0;
    transform[0][3] = 0.0f;
    transform[1][3] = 0.0f;
    transform[2][3] = 0.0f;
    switch (*(u8*)(rock + 0x230)) {
    case 0:
    case 4:
        oiwaScaleMtx(transform, 1.0f);
        shadowMode = 3;
        if (*(s32*)(rock + 0x240) == 1) {
            draw.b1c = 0;
            *(s8*)&draw.b1d = -1;
            shadowMode = -1;
            ((u8*)&draw.w10)[0] = 200;
            ((u8*)&draw.w10)[1] = 200;
            ((u8*)&draw.w10)[2] = 200;
        } else if (*(s32*)(rock + 0x240) == 2) {
            draw.b1c = 0;
            *(s8*)&draw.b1d = -1;
            shadowMode = -1;
            oiwaScaleMtx(transform, (f32)(60 - *(s32*)(rock + 0x248)) / 60.0f);
            ((u8*)&draw.w10)[0] = 200 - *(s32*)(rock + 0x248) * 2;
            ((u8*)&draw.w10)[1] = 200 - *(s32*)(rock + 0x248) * 2;
            ((u8*)&draw.w10)[2] = 200 - *(s32*)(rock + 0x248) * 2;
        }
        break;
    case 1:
        oiwaScaleMtx(transform, 0.8f);
        {
            f32 zero = 0.0f;
            if (*(f32*)(rock + 0x3c) != zero || *(f32*)(rock + 0x40) != zero || *(f32*)(rock + 0x44) != zero) {
                shadowMode = 3;
            } else {
                shadowMode = -1;
            }
        }
        break;
    case 2:
        oiwaScaleMtx(transform, 0.2f);
        shadowMode = 7;
        draw.w30 = 0x11;
        break;
    case 3:
        oiwaScaleMtx(transform, 1.0f);
        shadowMode = 3;
        if (*(s32*)(rock + 0x240) == 2) {
            *(s8*)&draw.b1d = -1;
            *(s8*)&draw.b1c = -1;
        }
        break;
    case 5: {
        f32 cosX;
        f32 angleY;
        f32 sinX;
        f32 sinY;
        f32 sinZ;
        f32 cosY;
        f32 sinXSinY;
        f32 cosZ;
        transform[0][3] = 0.0f;
        transform[1][3] = 0.0f;
        transform[2][3] = 0.0f;
        angleY = (f32)*(s32*)(rock + 0x244) / -10430.228f;
        f32 zeroAngle = 0.0f;
        sinX = sin(zeroAngle);
        sinY = sin(angleY);
        sinZ = sin(zeroAngle);
        cosX = cos(zeroAngle);
        cosY = cos(angleY);
        cosZ = cos(zeroAngle);
        f32 scale = 1.0f;
        sinXSinY = sinX * sinY;
        f32 cosXSinZ;
        f32 cosXCosZ;
        cosXCosZ = cosX * cosZ;
        cosXSinZ = cosX * sinZ;
        f32 sinXSinZ = sinX * sinZ;
        f32 sinXCosZ = sinX * cosZ;
        transform[0][0] = scale * (cosY * cosZ);
        transform[1][0] = scale * (cosY * sinZ);
        transform[2][0] = scale * -sinY;
        transform[0][1] = scale * (sinXSinY * cosZ - cosXSinZ);
        transform[1][1] = scale * (sinXSinY * sinZ + cosXCosZ);
        transform[2][1] = scale * (sinX * cosY);
        transform[0][2] = scale * (cosXCosZ * sinY + sinXSinZ);
        transform[1][2] = scale * (cosXSinZ * sinY - sinXCosZ);
        transform[2][2] = scale * (cosX * cosY);
        draw.w18 = transform;
        Actor_DrawTexture(rock, Archive10_GetResource('TIMG', lbl_8049C458[*(s32*)(rock + 0x240)]), &draw, -1, 0.0f, 0.0f, 0.0f);
        return;
    }
    }
    draw.w18 = transform;
    JGeometry::TVec3<f32> savedPos(OIWA_POS(rock));
    OIWA_POS(rock) += *(JGeometry::TVec3<f32>*)(rock + 0x254);
    if (*(s32*)(rock + 4) <= 8) {
        Actor_DrawSprite(rock, lbl_804636E8, *(s32*)(rock + 0x23c) + 0xb1, &draw, shadowMode, 1.0f, 1.0f);
    } else {
        Actor_DrawSobSprite(rock, lbl_804636FC, *(s32*)(rock + 0x23c), &draw, shadowMode, 0, 0, 1.0f, 1.0f);
    }
    *(Vec*)(rock + 0xc) = savedPos;
}

struct OiwaV3 { f32 x, y, z; };
struct OiwaRect { f32 x0, y0, x1, y1; };
extern "C" void Players_RegisterArea(OiwaRect* box, u32 room, u32 id);
extern "C" s32 CountPlayersStandingOn(u32 id);
extern "C" s32 fn_80238BC4(u32 id);
extern "C" void fn_80238E08(u32 id);
extern "C" s32 GetPlayerPushedActorHandle(s32 player);
extern "C" void PlayPlayerSoundByIndex(s32 player, s32 id);
extern "C" void fn_80238D50(u32 id);
extern "C" void WRTC_stepVecToward(void* vel, OiwaV3 target, f32 rate);
extern "C" void Actor_PlayJingle(void* this_, s32 id);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" s32 Actor_CreateByID(void* mgr, u32 fourCC, u32 owner, void* pos, u32 param, s32 p6, s32 p7);

static inline void oiwaBox(OiwaRect* b, char* this_) {
    f32 r = 16.0f;
    JGeometry::TVec2<f32>& p = *(JGeometry::TVec2<f32>*)(this_ + 0xc);
    ((JGeometry::TBox2<f32>*)b)->set(p.x - r, p.y - r, r + p.x, r + p.y);
}

static inline u8 oiwaBallIn(s32 i, s32 j, f32 x0, f32 y0, f32 x1, f32 y1) {
    JGeometry::TVec3<f32> pt;
    Players_GetCollisionProbePosition(i, j, &pt);
    u8 in = 0;
    f32 px, py;
    if ((px = pt.x) >= x0 && (py = pt.y) >= y0 && px < x1 && py < y1) {
        in = 1;
    }
    return in;
}

extern "C" void fn_800F555C(char* this_) {
    OiwaRect box;
    s32 dir;
    s32 present = 0;
    oiwaBox(&box, this_);
    for (s32 i = 0; i < 4; i++) {
        if (*(s32*)(this_ + 4) == GetPlayerRoom(i)) {
            present = 1;
        }
    }
    if (*(s32*)(this_ + 0x240) == 0) {
        Players_RegisterArea(&box, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198));
        if (CountPlayersStandingOn(*(u32*)(this_ + 0x198)) >= 2) {
            dir = fn_80238BC4(*(u32*)(this_ + 0x198));
            if (dir >= 0 && dir < 4) {
                *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
                switch (dir) {
                case 0:
                    *(f32*)(this_ + 0x254) = 3.0f;
                    break;
                case 1:
                    *(f32*)(this_ + 0x254) = -3.0f;
                    break;
                case 2:
                    *(f32*)(this_ + 0x258) = 3.0f;
                    break;
                case 3:
                    *(f32*)(this_ + 0x258) = -3.0f;
                    break;
                }
            }
        } else {
            if (*(s32*)(this_ + 0x244) < 60) {
                *(s32*)(this_ + 0x244) = 0;
            }
            *(f32*)(this_ + 0x254) = 0.0f;
            *(f32*)(this_ + 0x258) = 0.0f;
            *(f32*)(this_ + 0x25c) = 0.0f;
        }
        if (*(s32*)(this_ + 0x244) >= 60) {
            *(s32*)(this_ + 0x240) = 1;
            *(f32*)(this_ + 0x254) = 0.0f;
            *(f32*)(this_ + 0x258) = 0.0f;
            *(f32*)(this_ + 0x25c) = 0.0f;
            switch (dir) {
            case 0:
                *(s8*)(this_ + 0x232) = 0;
                *(u8*)(this_ + 0x234) = 0;
                break;
            case 1:
                *(s8*)(this_ + 0x232) = 1;
                *(u8*)(this_ + 0x234) = 1;
                break;
            case 2:
                *(s8*)(this_ + 0x232) = 2;
                *(u8*)(this_ + 0x234) = 2;
                break;
            case 3:
                *(s8*)(this_ + 0x232) = 3;
                *(u8*)(this_ + 0x234) = 3;
                break;
            }
            fn_80238E08(*(u32*)(this_ + 0x198));
            s32 id;
            for (s32 i = 0; i < 4; i++) {
                id = *(s32*)(this_ + 0x198);
                s32 r = GetPlayerPushedActorHandle(i);
                if (r == id) {
                    PlayPlayerSoundByIndex(i, 0x10012);
                }
            }
            fn_80238D50(*(u32*)(this_ + 0x198));
        }
    } else if (*(s32*)(this_ + 0x240) == 1) {
        *(u8*)(this_ + 0x231) = *(u8*)(this_ + 0x231) + 1;
        if (*(u8*)(this_ + 0x231) == 15) {
            *(s32*)(this_ + 0x23c) = *(s32*)(this_ + 0x23c) + 1;
            *(u8*)(this_ + 0x231) = 0;
        }
        *(s32*)(this_ + 0x23c) = *(s32*)(this_ + 0x23c) & 3;
        f32 vz;
        if (__fabsf(*(f32*)(this_ + 0x3c)) < 1.5f && __fabsf(*(f32*)(this_ + 0x40)) < 1.5f &&
            (vz = __fabsf(*(f32*)(this_ + 0x44)), 0.0f == vz)) {
            Players_RegisterArea(&box, *(u32*)(this_ + 4), *(u32*)(this_ + 0x198));
        } else {
            f32 z = 0.0f;
            if (z != *(f32*)(this_ + 0x3c) || z != *(f32*)(this_ + 0x40)) {
                Actor_PlaySound(this_, 0x30060, 0);
            }
            Actor_HitOverlappingPlayers(this_, 2, -1, 6);
        }
        s32 t = (u16)((u32(*)(void*, u32))getMapCellType)(this_ + 0xc, *(u32*)(this_ + 4));
        if (t == 3 || t == 0xe || t == 2) {
            OiwaV3 zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            WRTC_stepVecToward(this_ + 0x3c, zero, 0.22f);
            f32 z = 0.0f;
            if (z == *(f32*)(this_ + 0x3c) && z == *(f32*)(this_ + 0x40)) {
                AreaManager_ShakeRoom(GetAreaManager(), *(u32*)(this_ + 4), 0, 4.0f, 0.0f);
                SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x3cf, 0, 0, 0, 0, 1, 1.2f);
                Actor_PlaySound(this_, 0x4002c, 0);
                Actor_PlayJingle(this_, 3);
                *(s32*)(this_ + 0x240) = 2;
                *(s8*)(this_ + 0x232) = -1;
                for (s32 k = 0; k < 8; k++) {
                    JGeometry::TVec3<f32> pos;
                    pos.x = *(f32*)(this_ + 0xc);
                    pos.y = *(f32*)(this_ + 0x10);
                    pos.z = *(f32*)(this_ + 0x14);
                    pos.x = pos.x + (f32)(18 - (s32)(36.0f * gGameContext->rnd.get_ufloat_1()));
                    pos.y = pos.y + (f32)(18 - (s32)(36.0f * gGameContext->rnd.get_ufloat_1()));
                    Actor_CreateByID(GetActorPool(), 'KMRI', *(u32*)(this_ + 4), &pos, 3, -1, -1);
                }
            }
        }
        if (Actor_ResolveTerrainCollision(this_, 0, 0)) {
            *(f32*)(this_ + 0x3c) = 0.0f;
            *(f32*)(this_ + 0x40) = 0.0f;
            *(f32*)(this_ + 0x44) = 3.0f;
            *(s8*)(this_ + 0x233) = *(s8*)(this_ + 0x232);
            *(s8*)(this_ + 0x232) = -1;
            if (present == 1) {
                AreaManager_ShakeRoom(GetAreaManager(), *(u32*)(this_ + 4), 0, 2.0f, 0.0f);
                SpawnParticleEffect(*(u32*)(this_ + 4), this_ + 0xc, 0x3cf, 0, 0, 0, 0, 1, 1.2f);
                Actor_PlaySound(this_, 0x4002c, 0);
            }
        }
        if (*(s8*)(this_ + 0x232) == -1 && 0.0f == *(f32*)(this_ + 0x44)) {
            if ((s8)*(u8*)(this_ + 0x234) == 1) {
                switch (*(s8*)(this_ + 0x233)) {
                case 0:
                    *(s8*)(this_ + 0x232) = 3;
                    break;
                case 1:
                    *(s8*)(this_ + 0x232) = 2;
                    break;
                case 2:
                    *(s8*)(this_ + 0x232) = 0;
                    break;
                case 3:
                    *(s8*)(this_ + 0x232) = 1;
                    break;
                }
            } else {
                switch (*(s8*)(this_ + 0x233)) {
                case 0:
                    *(s8*)(this_ + 0x232) = 2;
                    break;
                case 1:
                    *(s8*)(this_ + 0x232) = 3;
                    break;
                case 2:
                    *(s8*)(this_ + 0x232) = 1;
                    break;
                case 3:
                    *(s8*)(this_ + 0x232) = 0;
                    break;
                }
            }
        }
    } else {
        s32 room;
        for (s32 i = 0; i < 4; i++) {
            room = *(s32*)(this_ + 4);
            s32 r = GetPlayerRoom(i);
            if (r == room) {
                f32 x0 = *(f32*)(this_ + 0x60);
                f32 y0 = *(f32*)(this_ + 0x64);
                f32 x1 = *(f32*)(this_ + 0x68);
                f32 y1 = *(f32*)(this_ + 0x6c);
                x0 += *(f32*)(this_ + 0xc);
                y0 += *(f32*)(this_ + 0x10);
                x1 += *(f32*)(this_ + 0xc);
                y1 += *(f32*)(this_ + 0x10);
                for (s32 j = 0; j < 8; j++) {
                    if (oiwaBallIn(i, j, x0, y0, x1, y1)) {
                        Players_MarkPlatformContact(i);
                        break;
                    }
                }
            }
        }
        return;
    }
    switch (*(s8*)(this_ + 0x232)) {
    case -1:
        break;
    case 0:
        *(f32*)(this_ + 0x3c) += 0.1f;
        if (*(f32*)(this_ + 0x3c) >= 2.0f) {
            *(f32*)(this_ + 0x3c) = 2.0f;
        }
        break;
    case 1:
        *(f32*)(this_ + 0x3c) -= 0.1f;
        if (*(f32*)(this_ + 0x3c) <= -2.0f) {
            *(f32*)(this_ + 0x3c) = -2.0f;
        }
        break;
    case 2:
        *(f32*)(this_ + 0x40) += 0.1f;
        if (*(f32*)(this_ + 0x40) >= 2.0f) {
            *(f32*)(this_ + 0x40) = 2.0f;
        }
        break;
    case 3:
        *(f32*)(this_ + 0x40) -= 0.1f;
        if (*(f32*)(this_ + 0x40) <= -2.0f) {
            *(f32*)(this_ + 0x40) = -2.0f;
        }
        break;
    }
    *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - 0.3f;
    OIWA_POS(this_) += OIWA_VEL(this_);
    if (*(f32*)(this_ + 0x14) <= 0.0f) {
        *(f32*)(this_ + 0x14) = 0.0f;
        *(f32*)(this_ + 0x44) = 0.0f;
    }
}

// Initialize each shared JAS pool once and register its destructor.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
