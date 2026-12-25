#include "types.h"
#include "Game/SinitPoolChain.h"
#include "JSystem/JGeometry/Vec.h"
#include "Game/ItemBase.h"
#include "JSystem/JMath/JMath.h"
#include "std/math.h"
#include "Game/SLR3.h"

extern "C" void* GetActorPool();
extern "C" void* ActorPool_GetByHandle(void* base, s32 id);
extern "C" void fn_80138B7C();
extern "C" void ReleaseEmitter(void*);
extern "C" void __dt__5ActorFv(void*, s32);
extern "C" void __dl__FPv(void*);
extern "C" char __vt__4SLR3[];
extern "C" char* lbl_8053AAF8;
extern "C" char* gSoundMgr;
extern "C" char lbl_80529DEC[];
extern "C" s32 fn_802DE814(s32);
extern "C" char* GetAreaManager();
extern "C" void Sound_StartBgm(void*, u32, s32, s32);
extern "C" s32 Actor_CreateByID(void*, u32, s32, void*, s32, s32, s32);
extern "C" void ApproachClamped(f32*, f32, f32, f32);
extern "C" u8 fn_8030C2A8(void*, void*);

// Byte 0x131df + room: the room is seen from the side.
static inline u8 Slr3_RoomFlag(s32 room) {
    u8* rooms = (u8*)GetAreaManager();
    return rooms[room + 0x131df];
}

static inline u8 Slr3_BothOnMap(void* map, JGeometry::TVec3<f32>& a, JGeometry::TVec3<f32>& b,
                                  f32 x0, f32 y0, f32 x1, f32 y1) {
    u8 ok = 0;
    a.set(x0, y0, 0.0f);
    if (fn_8030C2A8(map, &a)) {
        b.set(x1, y1, 0.0f);
        if (fn_8030C2A8(map, &b)) {
            ok = 1;
        }
    }
    return ok;
}

extern "C" char* lbl_8053AB10;
/* The two corners of a box are both on the map. */
static inline u8 Slr3_BoxOnMap(JGeometry::TVec3<f32>& a, JGeometry::TVec3<f32>& b,
                               f32 x0, f32 y0, f32 x1, f32 y1) {
    u8 ok = 0;
    void* map = *(void**)(lbl_8053AB10 + 0x24);
    a.set(x0, y0, 0.0f);
    if (fn_8030C2A8(map, &a)) {
        b.set(x1, y1, 0.0f);
        if (fn_8030C2A8(map, &b)) {
            ok = 1;
        }
    }
    return ok;
}

/* 0x19660d/0x3c6ef35f LCG at lbl_8053AAF8+0xB4, mantissa read as [0,1) */
static inline f32 Slr3_NextRandom(char* random) {
    *(u32*)(random + 0xb4) = *(u32*)(random + 0xb4) * 0x19660d + 0x3c6ef35f;
    u32 bits = (*(u32*)(random + 0xb4) >> 9) | 0x3f800000;
    return *(f32*)&bits - 1.0f;
}

static inline f32 Slr3_Rand01() {
    return Slr3_NextRandom(lbl_8053AAF8);
}

/* Move the tip (0x314) a tenth of the way to its target (0x320). */
static inline void Slr3_StepTip(char* self, f32 stepX, f32 stepY) {
    ApproachClamped((f32*)(self + 0x314), *(f32*)(self + 0x320), 0.1f, stepX);
    ApproachClamped((f32*)(self + 0x318), *(f32*)(self + 0x324), 0.1f, stepY);
}

static inline void Slr3_FollowTarget(char* self) {
    f32 dy = *(f32*)(self + 0x318) - *(f32*)(self + 0x324);
    f32 dx = *(f32*)(self + 0x314) - *(f32*)(self + 0x320);
    dx = std::fabsf(dx);
    dy = std::fabsf(dy);
    dx = 0.1f * dx;
    dy = 0.1f * dy;
    Slr3_StepTip(self, dx, dy);
}

/* Bring the tip's scale to `scale`; true once the tip is at its target. */
static inline bool Slr3_TipArrived(char* self, f32 scale) {
    f32 dx = *(f32*)(self + 0x314) - *(f32*)(self + 0x320);
    f32 dy = *(f32*)(self + 0x318) - *(f32*)(self + 0x324);
    ApproachClamped((f32*)(self + 0x27c), scale, 0.1f, 0.1f);
    return std::sqrtf(dx * dx + dy * dy) < 2.0f;
}

/* Random wait of 50 to 99 ticks. */
static inline s32 Slr3_RandomWait() {
    return (s32)(Slr3_Rand01() * 50.0f) + 0x32;
}

struct Slr3VT {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual u8 check();
};

extern "C" double sin(double);
extern "C" double cos(double);
extern const char lbl_804667D8[];
extern "C" void Actor_DrawSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
// Draw the SLR3 body, connecting segments, and spinning tip.
extern "C" void fn_80170008(SLR3DrawState* actor) {
    f32 sinXSinY, cosXSinZ, cosXCosZ;
    f32 sinX, sinY, sinZ, cosX, cosY, cosZ;
    f32 angleX, angleZ;
    DrawRec draw;
    Mtx transform;
    transform[0][3] = 0.0f;
    transform[1][3] = 0.0f;
    transform[2][3] = 0.0f;
    f32 bodyX = actor->mPos.x;
    f32 bodyY = actor->mPos.y;
    f32 bodyZ = actor->mPos.z;
    if (actor->mVariant == SLR3_COMPANION_VARIANT) {
        return;
    }
    if ((actor->mSpawnParam >> 27) != 0) {
        if (!((Slr3VT*)actor)->check()) {
            return;
        }
    }
    draw.ids[8] = actor->mPalette;
    Actor_DrawSprite(actor, lbl_804667D8, actor->mBodyFrame + SLR3_BODY_FRAME_BASE, &draw, 7, 1.0f, 1.0f);
    if (actor->unk_244 == 0) {
        draw.mSubLayer = 1;
    } else {
        draw.b20 = 0;
    }
    draw.ids[6] = 6;
    char* segmentCursor = (char*)actor;
    for (s32 segmentIndex = 0; segmentIndex < SLR3_SEGMENT_COUNT; segmentIndex++) {
        transform[0][0] = 0.5f;
        transform[0][1] = 0.0f;
        transform[0][2] = 0.0f;
        transform[1][0] = 0.0f;
        transform[1][1] = 0.5f;
        transform[1][2] = 0.0f;
        transform[2][0] = 0.0f;
        transform[2][1] = 0.0f;
        transform[2][2] = 0.5f;
        draw.mMatrix = transform;
        actor->mPos.x = ((SLR3DrawState*)segmentCursor)->mSegmentPositions[0].x;
        actor->mPos.y = ((SLR3DrawState*)segmentCursor)->mSegmentPositions[0].y;
        actor->mPos.z = ((SLR3DrawState*)segmentCursor)->mSegmentPositions[0].z;
        Actor_DrawSprite(actor, lbl_804667D8, SLR3_SEGMENT_FRAME, &draw, 7, 1.0f, 1.0f);
        segmentCursor += sizeof(Vec);
    }
    actor->mPos.x = bodyX;
    actor->mPos.y = bodyY;
    actor->mPos.z = bodyZ;
    if (actor->unk_244 == 0) {
        draw.mSubLayer = 2;
    } else {
        draw.b20 = 0;
    }
    f32 angleY = actor->mTipAngle;
    f32 tipScale = actor->mTipScale;
    angleX = 0.0f;
    angleZ = 0.0f;
    sinX = sin(angleX);
    sinY = sin(angleY);
    sinZ = sin(angleZ);
    cosX = cos(angleX);
    cosY = cos(angleY);
    cosZ = cos(angleZ);
    cosXCosZ = cosX * cosZ;
    sinXSinY = sinX * sinY;
    cosXSinZ = cosX * sinZ;
    transform[0][0] = tipScale * (cosY * cosZ);
    transform[1][0] = tipScale * (cosY * sinZ);
    transform[2][0] = tipScale * -sinY;
    transform[0][1] = tipScale * (sinXSinY * cosZ - cosXSinZ);
    transform[1][1] = tipScale * (sinXSinY * sinZ + cosXCosZ);
    transform[2][1] = tipScale * (sinX * cosY);
    transform[0][2] = tipScale * (cosXCosZ * sinY + sinX * sinZ);
    transform[1][2] = tipScale * (cosXSinZ * sinY - sinX * cosZ);
    transform[2][2] = tipScale * (cosX * cosY);
    draw.w30 = 0x11;
    draw.mMatrix = transform;
    if (actor->mVariant == SLR3_VARIANT_4) {
        draw.ids[6] = actor->mPalette;
        draw.mSubLayer = 0;
    }
    actor->mPos.x = actor->mTipPos.x;
    actor->mPos.y = actor->mTipPos.y;
    actor->mPos.z = actor->mTipPos.z;
    Actor_DrawSprite(actor, lbl_804667D8, SLR3_TIP_FRAME, &draw, 7, 1.0f, 1.0f);
    actor->mPos.x = bodyX;
    actor->mPos.y = bodyY;
    actor->mPos.z = bodyZ;
}

extern "C" s32 lbl_804A07D8[];
extern "C" char* lbl_8053AB10;
extern "C" void* lbl_8053AC98;
extern "C" u8 fn_801F2B20(void*, s32);
extern "C" void fn_801F2B7C(void*, s32, s32, s32);
extern "C" void Actor_PlaySound(void*, s32, s32);
extern "C" void fn_8030C210(void*, void*);
extern "C" u8 fn_8030C2A8(void*, void*);
extern "C" void ApproachClamped(f32*, f32, f32, f32);
extern "C" s32 Actor_FindOverlappingPlayer(void*, s32, s32, s32, s32);
extern "C" u8 fn_80237948(s32, void*);
extern "C" void* SpawnParticleEffect(s32, void*, f32, s32, s32, s32, s32, s32, s32);
extern "C" s32 fn_801F3D94(void*, s32);
extern "C" u8 fn_801F2618(void*, s32, s32);
extern "C" void Actor_FindNearestPlayer(void*, s32, u16*, s32*, f32*, s32*, s32, s32);
extern "C" JGeometry::TVec3<f32>* GetPlayerPosition(s32);
extern "C" u8 fn_801F2FAC(void*);
extern "C" u8 fn_801F2DB4(void*, u32, u32, s32);
extern "C" void fn_802A1688(void*, void*, s32, u32);
extern "C" void fn_80170450(char* self)
{
    struct Box4 {
        f32 v[4];
    };
    u16 ang = 0;
    f32 dist = 0.0f;
    s32 idx = 0;
    s32 quad = 0;
    static s32 directions[4] = { 0, 1, 2, 1 };
    static s32 delays[4] = { 10, 2, 10, 10 };
    static f32 offs[3][2] = { { -8.0f, 1.0f }, { -9.0f, 2.0f }, { -9.0f, 4.0f } };
    JGeometry::TVec3<f32> saved = *(JGeometry::TVec3<f32>*)(self + 0xc);
    Box4 bigBox;
    Box4 smallBox;
    JGeometry::TVec3<f32> b;
    JGeometry::TVec3<f32> a;
    f32 c[2];
    f32 x;
    f32 y = *(f32*)(self + 0x10);
    x = *(f32*)(self + 0xc);
    f32 x0 = *(f32*)(self + 0x60);
    f32 y0 = *(f32*)(self + 0x64);
    f32 x1 = *(f32*)(self + 0x68);
    f32 y1 = *(f32*)(self + 0x6c);
    f32 offx;
    f32 offy;
    if (*(u16*)(self + 0x94) == 5) {
        *(s32*)(self + 0x108) = 10000;
        fn_801F2B20(self, 0);
        fn_801F2B7C(self, 2, -1, 3);
        return;
    }
    if ((*(u32*)(self + 0x90) >> 27) != 0) {
        if (!((Slr3VT*)self)->check()) {
            return;
        }
    }
    if (*(s32*)(self + 0x26c) == 0) {
        if ((u8)lbl_8053AAF8[0x7f] == 1) {
            Sound_StartBgm(gSoundMgr, 0x1000021, 0, 0);
        }
        *(s32*)(self + 0x26c) = Actor_CreateByID(GetActorPool(), 0x534c5233, *(s32*)(self + 0x4), self + 0xc, 5, -1, -1);
    }
    if (*(u32*)(self + 0xb0) == 0) {
        Actor_PlaySound(self, 0x40087, 0);
        *(u32*)(self + 0xb0) = 0xa002204;
    }
    fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), self + 0xc);
    *(f32*)(self + 0x278) += 0.2f;
    {
        s32 n = *(s32*)(self + 0x258);
        offx = offs[n][0];
        offy = offs[n][1];
    }
    if (*(s32*)(self + 0x260) == 0) {
        *(f32*)(self + 0x314) = *(f32*)(self + 0xc);
        *(f32*)(self + 0x318) = *(f32*)(self + 0x10);
        *(f32*)(self + 0x31c) = *(f32*)(self + 0x14);
        *(f32*)(self + 0x314) += *(f32*)(self + 0x284) * JMath::sincosTable_.sinShort(*(s32*)(self + 0x24c)) + offx;
        *(f32*)(self + 0x318) += *(f32*)(self + 0x284) * JMath::sincosTable_.cosShort(*(s32*)(self + 0x24c)) + offy;
        *(f32*)(self + 0x31c) = 16.0f;
        *(f32*)(self + 0x320) = *(f32*)(self + 0x314);
        *(f32*)(self + 0x324) = *(f32*)(self + 0x318);
        *(f32*)(self + 0x328) = *(f32*)(self + 0x31c);
        *(s32*)(self + 0x24c) += *(s32*)(self + 0x250);
        if ((*(s32*)(self + 0x24c) & 0xf000) == 0) {
            if (*(s32*)(self + 0x254) == 0) {
                Actor_PlaySound(self, 0x50044, 0);
                *(s32*)(self + 0x254) = 1;
            }
        } else {
            *(s32*)(self + 0x254) = 0;
        }
    }
    if (*(s32*)(self + 0x244) == 0) {
        ApproachClamped((f32*)(self + 0x284), *(f32*)(self + 0x288), 0.7f, 3.0f);
    }
    {
        f32 dx = (*(f32*)(self + 0xc) + offx - *(f32*)(self + 0x314)) / 10.0f;
        f32 dy = (*(f32*)(self + 0x10) + offy - *(f32*)(self + 0x318)) / 10.0f;
        char* p = self;
        for (s32 i = 0; i < 10; i++) {
            *(JGeometry::TVec3<f32>*)(p + 0x29c) = *(JGeometry::TVec3<f32>*)(self + 0xc);
            *(f32*)(p + 0x29c) -= dx * i;
            *(f32*)(p + 0x2a0) -= dy * i;
            *(f32*)(p + 0x29c) += offx;
            *(f32*)(p + 0x2a0) += offy;
            *(f32*)(p + 0x2a4) = 16.0f;
            p += 0xc;
        }
    }
    *(f32*)(self + 0xc) = *(f32*)(self + 0x314);
    *(f32*)(self + 0x10) = *(f32*)(self + 0x318);
    *(f32*)(self + 0x14) = *(f32*)(self + 0x31c);
    {
        s32 id = *(s32*)(self + 0x26c);
        if (id != 0) {
            char* p = (char*)ActorPool_GetByHandle(GetActorPool(), id);
            if (p != 0) {
                *(JGeometry::TVec3<f32>*)(p + 0xc) = *(JGeometry::TVec3<f32>*)(self + 0x314);
            }
        }
    }
    if (*(s32*)(self + 0x108) > 0) {
        if (*(s32*)(self + 0x240) == 1) {
            Actor_PlaySound(self, 0x40087, 0);
        }
        for (s32 i = 0; i < 4; i++) {
            idx = Actor_FindOverlappingPlayer(self, 0, 0, 1, i);
            if (idx >= 0) {
                x0 += x;
                x1 += x;
                y0 += y;
                y1 += y;
                c[0] = (x0 - x1) * 0.5f + x1;
                c[1] = (y0 - y1) * 0.5f + y1;
                if (fn_80237948(idx, c)) {
                    SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 1.0f, 0x117, 0, 1, 0, 0, 1);
                    SpawnParticleEffect(*(s32*)(self + 0x4), self + 0xc, 1.0f, 0x118, 0, 1, 0, 0, 1);
                    Actor_PlaySound(self, 0x400d1, 0);
                }
            }
        }
    }
    *(f32*)(self + 0xc) = saved.x;
    *(f32*)(self + 0x10) = saved.y;
    *(f32*)(self + 0x14) = saved.z;
    if (fn_801F3D94(self, 1) != 0) {
        if (*(s32*)(self + 0x260) != 0) {
            *(f32*)(self + 0x320) = *(f32*)(self + 0xc);
            *(f32*)(self + 0x324) = *(f32*)(self + 0x10);
            *(f32*)(self + 0x328) = *(f32*)(self + 0x14);
            *(f32*)(self + 0x320) += *(f32*)(self + 0x284) * JMath::sincosTable_.sinShort(*(s32*)(self + 0x24c)) + offx;
            *(f32*)(self + 0x324) += *(f32*)(self + 0x284) * JMath::sincosTable_.cosShort(*(s32*)(self + 0x24c)) + offy;
            f32 adx = std::fabsf(*(f32*)(self + 0x314) - *(f32*)(self + 0x320));
            f32 ady = std::fabsf(*(f32*)(self + 0x318) - *(f32*)(self + 0x324));
            ApproachClamped((f32*)(self + 0x314), *(f32*)(self + 0x320), 0.1f, 0.1f * adx);
            ApproachClamped((f32*)(self + 0x318), *(f32*)(self + 0x324), 0.1f, 0.1f * ady);
            s32 id = *(s32*)(self + 0x26c);
            if (id != 0) {
                char* p = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (p != 0) {
                    *(JGeometry::TVec3<f32>*)(p + 0xc) = *(JGeometry::TVec3<f32>*)(self + 0x314);
                }
            }
        }
        fn_801F2618(self, 0, 0);
        if (*(s32*)(self + 0x108) <= 0) {
            s32 id = *(s32*)(self + 0x26c);
            if (id != 0) {
                char* p = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (p != 0) {
                    p[0x11c] = 0;
                    *(s32*)(self + 0x26c) = 0;
                }
            }
            return;
        }
    }
    Actor_FindNearestPlayer(self, *(s32*)(self + 0x198), &ang, &quad, &dist, &idx, 0, 0);
    if (idx >= 0) {
        JGeometry::TVec3<f32>* v = GetPlayerPosition(idx);
        *(f32*)(self + 0x32c) = v->x;
        *(f32*)(self + 0x330) = v->y;
        *(f32*)(self + 0x334) = v->z;
    }
    if (Slr3_RoomFlag(*(s32*)(self + 0x4)) != 0) {
        *(f32*)(self + 0x10) = *(f32*)(self + 0x10) - *(f32*)(self + 0x14);
        *(f32*)(self + 0x14) = 0.0f;
        *(f32*)(self + 0x44) = 0.0f;
        *(f32*)(self + 0x294) = 3.0f;
    }
    ApproachClamped((f32*)(self + 0x3c), *(f32*)(self + 0x290), 0.3f, 1.0f);
    ApproachClamped((f32*)(self + 0x40), *(f32*)(self + 0x294), 0.3f, 1.0f);
    ((JGeometry::TVec3<f32>*)(self + 0xc))->add(*(JGeometry::TVec3<f32>*)(self + 0x3c));
    if (*(s32*)(self + 0x230) != 4) {
        u8 hit = 0;
        if (*(s32*)(self + 0x270) == 0 && quad == -1) {
            hit = 1;
        }
        if (fn_801F2FAC(self)) {
            hit = 1;
        }
        if (hit == 1) {
            *(f32*)(self + 0x298) = 0.0f;
            *(f32*)(self + 0x294) = 0.0f;
            *(f32*)(self + 0x290) = 0.0f;
            *(f32*)(self + 0x288) = 10.0f;
            *(s32*)(self + 0x240) = 30;
            switch (*(u16*)(self + 0x94)) {
            case 2:
                break;
            case 3:
                *(s32*)(self + 0x250) = 100;
                *(s32*)(self + 0x25c) = 0;
                *(f32*)(self + 0x27c) = 1.0f;
                break;
            case 1:
                *(s32*)(self + 0x23c) = 90;
                *(s32*)(self + 0x25c) = 1;
                *(f32*)(self + 0x27c) = 1.0f;
                break;
            }
            if (*(s32*)(self + 0x108) <= 0) {
                s32 id = *(s32*)(self + 0x26c);
                if (id != 0) {
                    char* p = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                    if (p != 0) {
                        p[0x11c] = 0;
                        *(s32*)(self + 0x26c) = 0;
                    }
                }
            }
            if (*(u16*)(self + 0x94) == 0) {
                if (*(s32*)(self + 0x268) != *(s32*)(self + 0x108)) {
                    if (*(s32*)(self + 0x264) < 2) {
                        *(s32*)(self + 0x250) = (s32)(1.9f * (f32)*(s32*)(self + 0x250));
                        *(s32*)(self + 0x264) = *(s32*)(self + 0x264) + 1;
                    }
                    *(s32*)(self + 0x268) = *(s32*)(self + 0x108);
                }
            }
            *(s32*)(self + 0x230) = 4;
        }
        if ((u8)lbl_8053AAF8[0x7f] == 0) {
            s32 hp = *(s32*)(self + 0x108);
            f32 vx = *(f32*)(self + 0x3c);
            f32 vy = *(f32*)(self + 0x40);
            f32 vz = *(f32*)(self + 0x44);
            if (fn_801F2DB4(self, 0x48424d42, 0x4e554c4c, 0) && hp != *(s32*)(self + 0x108)) {
                *(f32*)(self + 0x3c) = vx;
                *(f32*)(self + 0x40) = vy;
                *(f32*)(self + 0x44) = vz;
                *(s32*)(self + 0xd8) = 0;
                *(s32*)(self + 0xdc) = 0;
            }
        }
    }
    fn_801F2B7C(self, -100, -1, 1);
    fn_801F2618(self, 0, 0);
    switch (*(s32*)(self + 0x230)) {
    case 0:
        if (*(u16*)(self + 0x94) == 2) {
            *(f32*)(self + 0x284) = dist;
            if (*(f32*)(self + 0x284) > 100.0f) {
                *(f32*)(self + 0x284) = 100.0f;
            }
        } else if (*(s32*)(self + 0x240) == 0) {
            *(f32*)(self + 0x288) = 70.0f;
        }
        break;
    case 1:
        switch (*(s32*)(self + 0x25c)) {
        case 0:
            if (*(s32*)(self + 0x23c) == 0) {
                Actor_PlaySound(self, 0x40087, 0);
                *(s32*)(self + 0x23c) = 90;
                *(s32*)(self + 0x250) = 0xdac;
                *(f32*)(self + 0x298) = 0.0f;
                *(f32*)(self + 0x294) = 0.0f;
                *(f32*)(self + 0x290) = 0.0f;
                *(s32*)(self + 0x25c) = *(s32*)(self + 0x25c) + 1;
            }
            break;
        case 1:
            if (*(s32*)(self + 0x23c) == 0) {
                *(s32*)(self + 0x23c) = 60;
                *(s32*)(self + 0x250) = 1500;
                *(s32*)(self + 0x25c) = *(s32*)(self + 0x25c) + 1;
            }
            break;
        case 2:
            ApproachClamped((f32*)(self + 0x288), 100.0f, 0.3f, 3.0f);
            ApproachClamped((f32*)(self + 0x27c), 2.0f, 0.2f, 0.2f);
            if (*(s32*)(self + 0x23c) == 0) {
                *(s32*)(self + 0x25c) = *(s32*)(self + 0x25c) + 1;
            }
            break;
        case 3:
            ApproachClamped((f32*)(self + 0x288), 10.0f, 0.3f, 3.0f);
            ApproachClamped((f32*)(self + 0x27c), 1.0f, 0.2f, 0.2f);
            if (std::fabsf(*(f32*)(self + 0x288) - 10.0f) < 0.1f) {
                *(s32*)(self + 0x23c) = Slr3_RandomWait();
                *(f32*)(self + 0x288) = 10.0f;
                *(f32*)(self + 0x27c) = 1.0f;
                *(s32*)(self + 0x25c) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (*(s32*)(self + 0x25c)) {
        case 0:
            *(s32*)(self + 0x250) = *(s32*)(self + 0x250) + 100;
            if (*(s32*)(self + 0x250) > 3000) {
                *(s32*)(self + 0x250) = 3000;
            }
            if (*(s32*)(self + 0x23c) == 0) {
                x0 += x;
                y0 += y;
                x1 += x;
                y1 += y;
                if (Slr3_BothOnMap(*(void**)(lbl_8053AB10 + 0x24), a, b, x0, y0, x1, y1)) {
                    if (idx >= 0) {
                        *(JGeometry::TVec3<f32>*)(self + 0x320) = *GetPlayerPosition(idx);
                        s32 id = *(s32*)(self + 0x26c);
                        if (id != 0) {
                            char* p = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                            if (p != 0) {
                                bigBox.v[0] = -12.0f;
                                bigBox.v[1] = -12.0f;
                                bigBox.v[2] = 12.0f;
                                bigBox.v[3] = 12.0f;
                                *(Box4*)(p + 0x60) = bigBox;
                            }
                        }
                    }
                    *(f32*)(self + 0x298) = 0.0f;
                    *(f32*)(self + 0x294) = 0.0f;
                    *(f32*)(self + 0x290) = 0.0f;
                    *(s32*)(self + 0x260) = 1;
                    *(s32*)(self + 0x25c) = *(s32*)(self + 0x25c) + 1;
                    Actor_PlaySound(self, 0x40087, 0);
                }
            }
            break;
        case 1: {
            f32 dy = *(f32*)(self + 0x318) - *(f32*)(self + 0x324);
            f32 dx = *(f32*)(self + 0x314) - *(f32*)(self + 0x320);
            dx = std::fabsf(dx);
            dy = std::fabsf(dy);
            dx = 0.1f * dx;
            dy = 0.1f * dy;
            ApproachClamped((f32*)(self + 0x314), *(f32*)(self + 0x320), 0.1f, dx);
            ApproachClamped((f32*)(self + 0x318), *(f32*)(self + 0x324), 0.1f, dy);
            fn_802A1688(lbl_8053AC98, self + 0x314, *(s32*)(self + 0x4), 0x4e554c4c);
            dx = *(f32*)(self + 0x314) - *(f32*)(self + 0x320);
            dy = *(f32*)(self + 0x318) - *(f32*)(self + 0x324);
            ApproachClamped((f32*)(self + 0x27c), 2.0f, 0.1f, 0.1f);
            if (std::sqrtf(dx * dx + dy * dy) < 2.0f) {
                *(f32*)(self + 0x27c) = 2.0f;
                *(JGeometry::TVec3<f32>*)(self + 0x320) = *(JGeometry::TVec3<f32>*)(self + 0xc);
                *(f32*)(self + 0x320) += *(f32*)(self + 0x284) * JMath::sincosTable_.sinShort(*(s32*)(self + 0x24c)) + offx;
                *(f32*)(self + 0x324) += *(f32*)(self + 0x284) * JMath::sincosTable_.cosShort(*(s32*)(self + 0x24c)) + offy;
                *(s32*)(self + 0x23c) = 20;
                *(s32*)(self + 0x25c) = *(s32*)(self + 0x25c) + 1;
            }
            break;
        }
        case 2:
            if (*(s32*)(self + 0x23c) == 0) {
                f32 dy = *(f32*)(self + 0x318) - *(f32*)(self + 0x324);
                f32 dx = *(f32*)(self + 0x314) - *(f32*)(self + 0x320);
                dx = std::fabsf(dx);
                dy = std::fabsf(dy);
                dx = 0.1f * dx;
                dy = 0.1f * dy;
                ApproachClamped((f32*)(self + 0x314), *(f32*)(self + 0x320), 0.1f, dx);
                ApproachClamped((f32*)(self + 0x318), *(f32*)(self + 0x324), 0.1f, dy);
                ApproachClamped((f32*)(self + 0x27c), 1.0f, 0.1f, 0.1f);
                dx = *(f32*)(self + 0x314) - *(f32*)(self + 0x320);
                dy = *(f32*)(self + 0x318) - *(f32*)(self + 0x324);
                if (std::sqrtf(dx * dx + dy * dy) < 2.0f) {
                    *(f32*)(self + 0x27c) = 1.0f;
                    *(s32*)(self + 0x23c) = Slr3_RandomWait();
                    *(s32*)(self + 0x250) = 100;
                    *(s32*)(self + 0x260) = 0;
                    *(s32*)(self + 0x25c) = 0;
                    s32 id = *(s32*)(self + 0x26c);
                    if (id != 0) {
                        char* p = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                        if (p != 0) {
                            smallBox.v[0] = -8.0f;
                            smallBox.v[1] = -8.0f;
                            smallBox.v[2] = 8.0f;
                            smallBox.v[3] = 8.0f;
                            *(Box4*)(p + 0x60) = smallBox;
                        }
                    }
                }
            }
            break;
        }
        break;
    case 3:
        if (*(s32*)(self + 0x240) == 0) {
            *(f32*)(self + 0x288) = 70.0f;
            if (*(s32*)(self + 0x23c) == 0) {
                char* e = *(char**)(self + 0x28c);
                if (e == 0) {
                    *(void**)(self + 0x28c) = SpawnParticleEffect(*(s32*)(self + 0x4), self + 0x314, 0.3f, 0x19f, 0, 2, 0, 0, 1);
                } else {
                    f32 ty = *(f32*)(self + 0x318);
                    ty += 16.0f;
                    ((JGeometry::TVec3<f32>*)(e + 0xa4))->set(*(f32*)(self + 0x314), ty, *(f32*)(self + 0x31c));
                }
                Actor_CreateByID(GetActorPool(), 0x424c5a45, *(s32*)(self + 0x4), self + 0x314, 0xe0c0, -1, -1);
                *(s32*)(self + 0x23c) = 2;
            }
        }
        break;
    case 4:
        if (quad != -1) {
            *(s32*)(self + 0x230) = 0;
            if (*(u16*)(self + 0x94) == 1) {
                *(s32*)(self + 0x23c) = Slr3_RandomWait();
                *(s32*)(self + 0x230) = 1;
            }
            if (*(u16*)(self + 0x94) == 3) {
                *(s32*)(self + 0x23c) = Slr3_RandomWait();
                *(s32*)(self + 0x260) = 0;
                *(s32*)(self + 0x250) = 100;
                *(f32*)(self + 0x27c) = 1.0f;
                *(f32*)(self + 0x288) = 10.0f;
                *(s32*)(self + 0x230) = 2;
            }
            if (*(u16*)(self + 0x94) == 4) {
                *(s32*)(self + 0x23c) = 0;
                *(s32*)(self + 0x230) = 3;
            }
        }
        break;
    }
    {
        s32 st = *(s32*)(self + 0x230);
        if (st != 4 && *(s32*)(self + 0x260) == 0) {
            if (quad != -1) {
                if (st != 1 || *(s32*)(self + 0x25c) != 1) {
                    *(f32*)(self + 0x290) = *(f32*)(self + 0x280) * JMath::sincosTable_.sinShort(ang);
                    *(f32*)(self + 0x294) = *(f32*)(self + 0x280) * JMath::sincosTable_.cosShort(ang);
                }
            } else if (*(s32*)(self + 0x270) == 1) {
                f32 dx = *(f32*)(self + 0x32c) - *(f32*)(self + 0xc);
                f32 dy = *(f32*)(self + 0x330) - *(f32*)(self + 0x10);
                f32 angle = JMath::atanTable_.atan2_(dx, dy);
                angle *= 10430.378f;
                *(f32*)(self + 0x290) = *(f32*)(self + 0x280) * JMath::sincosTable_.sinShort((s32)angle);
                angle = JMath::atanTable_.atan2_(dx, dy);
                angle *= 10430.378f;
                *(f32*)(self + 0x294) = *(f32*)(self + 0x280) * JMath::sincosTable_.cosShort((s32)angle);
            }
            if (*(s32*)(self + 0x238) == 0) {
                *(s32*)(self + 0x248) = *(s32*)(self + 0x248) + 1;
                *(s32*)(self + 0x248) = *(s32*)(self + 0x248) & 3;
                *(s32*)(self + 0x238) = delays[*(s32*)(self + 0x248)];
                *(s32*)(self + 0x258) = directions[*(s32*)(self + 0x248)];
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        char* p = self + i * 4;
        if (*(s32*)(p + 0x234) > 0) {
            *(s32*)(p + 0x234) -= 1;
        }
    }
}

extern "C" void fn_801719C0(void* this_) {
    char* p = (char*)this_;
    if (*(s32*)(p + 0x108) > 0) {
        return;
    }
    s32 id = *(s32*)(p + 0x26c);
    if (id != 0) {
        void* base = GetActorPool();
        void* found = ActorPool_GetByHandle(base, id);
        if (found != 0) {
            *(u8*)((char*)found + 0x11c) = 0;
            *(s32*)(p + 0x26c) = 0;
        }
    }
}

extern "C" void* fn_80171A28(char* self, s16 flag) {
    if (self != 0) {
        *(char**)self = __vt__4SLR3;
        if (*(u16*)(self + 0x94) != 5) {
            s32 st = *(s32*)(lbl_8053AAF8 + 0x4c);
            if (st != 9 && st != 0xb && *(s32*)(self + 0x108) != 0) {
                fn_80138B7C();
            }
            s32 id = *(s32*)(self + 0x26c);
            if (id != 0) {
                char* p = (char*)ActorPool_GetByHandle(GetActorPool(), id);
                if (p != 0) {
                    p[0x11c] = 0;
                }
            }
        }
        ReleaseEmitter(*(void**)(self + 0x28c));
        __dt__5ActorFv(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// Initialize the SLR3 variant, its segment positions, and its companion actor from the spawn parameters.
extern "C" void fn_80171AF8(char* actor) {
    *(u16*)(actor + 0x94) = *(u32*)(actor + 0x90) & 0xff;
    *(u32*)(actor + 0x270) = (*(u32*)(actor + 0x90) >> 8) & 1;
    *(f32*)(actor + 0x60) = -8.0f;
    *(f32*)(actor + 0x64) = -8.0f;
    *(f32*)(actor + 0x68) = 8.0f;
    *(f32*)(actor + 0x6c) = 8.0f;
    *(f32*)(actor + 0x80) = -8.0f;
    *(f32*)(actor + 0x84) = -8.0f;
    *(f32*)(actor + 0x88) = 8.0f;
    *(f32*)(actor + 0x8c) = 8.0f;
    *(s32*)(actor + 0x248) = 0;
    *(s32*)(actor + 0x24c) = 0;
    *(s32*)(actor + 0x250) = 0;
    *(s32*)(actor + 0x254) = 0;
    *(s32*)(actor + 0x234) = 0;
    *(s32*)(actor + 0x238) = 0;
    *(s32*)(actor + 0x23c) = 0;
    *(s32*)(actor + 0x240) = 0;
    *(s32*)(actor + 0x244) = 0;
    *(JGeometry::TVec3<f32>*)(actor + 0x29c) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x2a8) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x2b4) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x2c0) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x2cc) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x2d8) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x2e4) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x2f0) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x2fc) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x308) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(JGeometry::TVec3<f32>*)(actor + 0x314) = *(JGeometry::TVec3<f32>*)(actor + 0xc);
    *(f32*)(actor + 0x298) = 0.0f;
    *(f32*)(actor + 0x294) = 0.0f;
    *(f32*)(actor + 0x290) = 0.0f;
    *(f32*)(actor + 0x44) = 0.0f;
    *(f32*)(actor + 0x40) = 0.0f;
    *(f32*)(actor + 0x3c) = 0.0f;
    *(f32*)(actor + 0x280) = 0.3f;
    *(f32*)(actor + 0x278) = 0.0f;
    *(f32*)(actor + 0x27c) = 1.5f;
    *(s32*)(actor + 0xb0) = 0xa002204;
    *(s32*)(actor + 0xbc) = 3;
    *(s32*)(actor + 0x28c) = 0;
    *(s32*)(actor + 0x264) = 0;
    if ((u8)fn_802DE814(0xa002204) == 1) {
        *(s32*)(actor + 0x108) = 0x10;
    }
    if (*(s32*)(lbl_80529DEC + 0x118) == 0 && *(s32*)(lbl_80529DEC + 0x11c) == 3) {
        *(s32*)(actor + 0x108) = 0x18;
    }
    *(s32*)(actor + 0x268) = *(s32*)(actor + 0x108);
    *(s32*)(actor + 0x258) = 0;
    *(f32*)(actor + 0x284) = 0.0f;
    *(f32*)(actor + 0x288) = 70.0f;
    *(s32*)(actor + 0x118) = 0x10;
    ((JGeometry::TVec3<f32>*)(actor + 0x32c))->set(*(JGeometry::TVec3<f32>*)(actor + 0xc));
    if (*(s32*)(lbl_80529DEC + 0x118) == 0 && *(s32*)(lbl_80529DEC + 0x11c) == 3) {
        char* stage = GetAreaManager();
        if (*(s32*)(stage + 0x18) == 3) {
            char* stageInfo = GetAreaManager();
            if (*(s32*)(stageInfo + 0x14) == 1) {
                *(s32*)(actor + 0x244) = 0x64;
            }
        }
    }
    *(s32*)(actor + 0x260) = 0;
    *(s32*)(actor + 0x25c) = 0;
    *(s32*)(actor + 0x98) = 2;
    *(s32*)(actor + 0x250) = 0x47e;
    char* randomState = lbl_8053AAF8;
    *(u32*)(randomState + 0xb4) = *(u32*)(randomState + 0xb4) * 0x19660d + 0x3c6ef35f;
    {
        u32 randomFloatBits = (*(u32*)(randomState + 0xb4) >> 9) | 0x3f800000;
        *(s32*)(actor + 0x23c) = (s32)((*(f32*)&randomFloatBits - 1.0f) * 100.0f) + 0x64;
    }
    *(u8*)(actor + 0x274) = 8;
    *(s32*)(actor + 0x26c) = 0;
    *(s32*)(actor + 0x230) = 0;
    switch (*(u16*)(actor + 0x94)) {
    case 0:
        *(s32*)(actor + 0x250) = 0x190;
        break;
    case 3: {
        *(u8*)(actor + 0x274) = 6;
        char* randomState = lbl_8053AAF8;
        *(u32*)(randomState + 0xb4) = *(u32*)(randomState + 0xb4) * 0x19660d + 0x3c6ef35f;
        {
            u32 randomFloatBits = (*(u32*)(randomState + 0xb4) >> 9) | 0x3f800000;
            *(s32*)(actor + 0x23c) = (s32)((*(f32*)&randomFloatBits - 1.0f) * 50.0f) + 0x32;
        }
        *(s32*)(actor + 0x250) = 0x64;
        *(f32*)(actor + 0x27c) = 1.0f;
        *(f32*)(actor + 0x288) = 10.0f;
        *(s32*)(actor + 0x230) = 2;
        break;
    }
    case 1:
        *(u8*)(actor + 0x274) = 4;
        *(f32*)(actor + 0x27c) = 1.0f;
        *(f32*)(actor + 0x288) = 10.0f;
        *(s32*)(actor + 0x230) = 1;
        break;
    case 2:
        *(u8*)(actor + 0x274) = 2;
        break;
    case 4:
        *(s32*)(actor + 0x23c) = 0x32;
        *(u8*)(actor + 0x274) = 3;
        *(s32*)(actor + 0x230) = 3;
        break;
    case 5:
        *(s32*)(actor + 0x114) = 4;
        *(s32*)(actor + 0x108) = 0x2710;
        *(u8*)(actor + 0x1a8) = 0;
        break;
    }
    if ((*(u32*)(actor + 0x90) >> 27) != 0) {
        *(s32*)(actor + 0xb0) = 0;
    } else {
        if (*(u16*)(actor + 0x94) != 5) {
            *(s32*)(actor + 0x26c) = Actor_CreateByID(GetActorPool(), 'SLR3', *(s32*)(actor + 0x4), actor + 0xc, 5, -1, -1);
            if ((u8)lbl_8053AAF8[0x7f] == 1) {
                Sound_StartBgm(gSoundMgr, 0x1000021, 0, 0);
            }
        }
    }
}

