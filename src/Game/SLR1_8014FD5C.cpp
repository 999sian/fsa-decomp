#define JGEOMETRY_VEC2_OUT_OF_LINE_CTOR
#include "Game/RegionalOffsets.h"
#include "types.h"
#include "JSystem/JGeometry/Box.h"
#include "JSystem/JMath/JMath.h"
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "Game/ItemBase.h"
#include "Game/Slr1Draw.h"
#include <math.h>

#pragma auto_inline off

class Actor;

extern "C" {
void* GetActorPool();
s32 Actor_Spawn(void* pool, u32 type, u32 owner, const Vec* position, u32 parameter);
s32 fn_801F7818(void* pool, u32 type, s32 owner, Actor** output, s32 excludedID);
s32 Actor_CreateByID(void* pool, u32 type, u32 owner, const Vec* position,
                     u32 parameter, s32 arg6, s32 arg7);
Actor* ActorPool_GetByHandle(void* pool, s32 id);
u8 fn_801F2618(Actor* actor, f32* output, u32 flags);
void* GetAreaManager();
s16 DirectionToAngle(u32 dir);
u16 getMapCellType(void* pos, s32 room);
u8 fn_802DE9A0(void);
u8 fn_802DCD0C(void* room);
u8 fn_8030C210(void* camera, const Vec* position);

extern u8* lbl_8053AAF8;
extern u8* lbl_8053AB10;
extern const f32 lbl_8053D258;
extern const f32 lbl_8053D25C;
extern const f32 lbl_8053D2B0;
extern const f64 lbl_8053D2F8;
extern const f64 lbl_8053D300;
extern const f64 lbl_8053D308;
extern const f32 lbl_8053D310;
extern const f32 lbl_8053D288;
extern u8 sincosTable___5JMath[];
extern const f32 lbl_8053D314;
static s32 lbl_804BF850[4];
extern s32 lbl_8053AB44;
extern s32 lbl_8053AB48;
extern s32 lbl_80539F68;
}

extern "C" void SpawnParticleEffect(u32, const Vec*, s32, s32, s32, s32, s32, s32, f32);
extern "C" void __dt__5ActorFv(Actor*, s16);
extern "C" void __dl__FPv(void*);
extern u8 lbl_8049FCA0[];
extern const f32 lbl_8053D268;
extern "C" void Actor_DrawSobSprite(void* this_, const char* name, s32 id, DrawRec* rec, s32 a, s32 b, s32 c, f32 s0, f32 s1);
extern char lbl_80465DBC[];
extern char lbl_80465DD0[];

static inline f32 slr1Sin(f32 x) { return sin(x); }
static inline f32 slr1Cos(f32 x) { return cos(x); }
static inline void slr1RotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = slr1Sin(ax);
    f32 sy = slr1Sin(ay);
    f32 sz = slr1Sin(az);
    cx = slr1Cos(ax);
    f32 cy = slr1Cos(ay);
    f32 cz = slr1Cos(az);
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

// Draws SLR1 with the sprite bank, transform, and flash for its current state.
extern "C" void fn_8014FD5C(Actor* actor)
{
    u8* base = (u8*)actor;
    Slr1DrawFields* draw = (Slr1DrawFields*)(base + 0x230);
    DrawRec drawRecord;
    f32 transform[3][4];
    s32 drawMode = 0;
    u8 flash;
    u32 spawnParam;
    s32 behaviorState;
    u16 visibilityState;

    transform[0][3] = 0.0f;
    transform[1][3] = 0.0f;
    transform[2][3] = 0.0f;

    visibilityState = *(u16*)(base + 0x94);
    if (visibilityState == SLR1_HIDDEN) {
        return;
    }
    drawRecord.ids[2] = draw->animationFrame;
    if (draw->variant != 1 && draw->variant != 3) {
        if (*(u32*)(base + 0x90) == 2 || *(u32*)(base + 0x90) == 3 || *(u32*)(base + 0x90) == 1) {
            drawRecord.ids[8] = draw->animationFrame;
        }
        if (*(u16*)(base + 0x94) >= 6 && *(u16*)(base + 0x94) <= 9) {
            drawRecord.ids[2] = 0xb;
        }
        if (draw->behaviorState == SLR1_ROTATING) {
            f32 angle = draw->rotationY;
            f32 scale = draw->uniformScale;
            f32 zero = 0.0f;
            slr1RotMtx(transform, zero, angle, zero, scale);
            drawRecord.w18 = transform;
            if (*(u32*)(base + 0x90) == 2 || *(u32*)(base + 0x90) == 3 || *(u32*)(base + 0x90) == 1) {
                Actor_DrawSobSprite(actor, lbl_80465DBC, draw->spriteOffset + SLR1_ENEMY_BOTH2_SPRITE_BASE, &drawRecord, 0, 0, 0, lbl_8053D25C, lbl_8053D25C);
                return;
            }
            Actor_DrawSobSprite(actor, lbl_80465DD0, draw->spriteOffset + SLR1_ENEMY_BOTH_SPRITE_BASE, &drawRecord, 0, 0, 0, lbl_8053D25C, lbl_8053D25C);
            return;
        }
    }

    spawnParam = *(u32*)(base + 0x90);
    if (spawnParam == 6 || draw->variant == 3) {
        f32 x, y, z;
        z = *(f32*)(base + 0x5c);
        y = *(f32*)(base + 0x58);
        x = *(f32*)(base + 0x54);
        transform[0][0] = x;
        transform[0][1] = 0.0f;
        transform[0][2] = 0.0f;
        transform[1][0] = 0.0f;
        transform[1][1] = y;
        transform[1][2] = 0.0f;
        transform[2][0] = 0.0f;
        transform[2][1] = 0.0f;
        transform[2][2] = z;
        drawRecord.w18 = transform;
        drawMode = 3;
    }

    behaviorState = draw->behaviorState;
    if (behaviorState == SLR1_FLASHING) {
        s32 frame = draw->stateFrame;
        flash = 0;
        if (frame < 100) {
            if (frame < 50) {
                if ((frame & 4) == 0) {
                    flash = 1;
                }
            } else {
                if ((frame & 8) == 0) {
                    flash = 1;
                }
            }
        }
        if (flash == 1) {
            *((u8*)&drawRecord + 0x14) = 0x50;
        }
    }
    if (draw->behaviorState == SLR1_SCALED) {
        f32 x, y, z;
        z = *(f32*)(base + 0x5c);
        y = *(f32*)(base + 0x58);
        x = *(f32*)(base + 0x54);
        transform[0][0] = x;
        transform[0][1] = 0.0f;
        transform[0][2] = 0.0f;
        transform[1][0] = 0.0f;
        transform[1][1] = y;
        transform[1][2] = 0.0f;
        transform[2][0] = 0.0f;
        transform[2][1] = 0.0f;
        transform[2][2] = z;
        drawRecord.w18 = transform;
    }

    s32 gbaScaleMode = 0;
    if (*(s32*)(base + 4) >= 8 && (*(u32*)(base + 0x90) == 6 || draw->variant == 3)) {
        gbaScaleMode = 1;
    }
    if (draw->variant == 1 || draw->variant == 3) {
        Actor_DrawSobSprite(actor, lbl_80465DD0, draw->spriteOffset + SLR1_ENEMY_BOTH_VARIANT_SPRITE_BASE, &drawRecord, drawMode, gbaScaleMode, 0, lbl_8053D25C, lbl_8053D25C);
    } else if (*(u32*)(base + 0x90) != 2 && *(u32*)(base + 0x90) != 3 && *(u32*)(base + 0x90) != 1) {
        Actor_DrawSobSprite(actor, lbl_80465DD0, draw->spriteOffset + SLR1_ENEMY_BOTH_SPRITE_BASE, &drawRecord, drawMode, gbaScaleMode, 0, lbl_8053D25C, lbl_8053D25C);
    } else {
        Actor_DrawSobSprite(actor, lbl_80465DBC, draw->spriteOffset + SLR1_ENEMY_BOTH2_SPRITE_BASE, &drawRecord, drawMode, gbaScaleMode, 0, lbl_8053D25C, lbl_8053D25C);
    }
}

extern "C" u16 fn_80226998(JGeometry::TVec2<f32>* pos, u32 room);
extern "C" void fn_801546F4(JGeometry::TBox2<f32>* box, const JGeometry::TBox2<f32>* other);
extern "C" void fn_801546E8(JGeometry::TVec2<f32>* vector, f32 x, f32 y);
extern "C" void fn_801546D0(JGeometry::TVec3<f32>* vector, const JGeometry::TVec3<f32>* other);
extern "C" u8 fn_80154698();
extern "C" u32 fn_8015461C(const Actor* actor);
extern "C" void fn_80154614(Actor* actor, u32 value);
extern const f32 lbl_8053D260, lbl_8053D264, lbl_8053D26C;
extern "C" void fn_801546BC(JGeometry::TVec3<f32>*);
extern "C" Actor* fn_8015445C(s32);
extern "C" s32 fn_801544C0(const Actor*);
extern "C" void fn_801545F0(JGeometry::TVec3<f32>*, const JGeometry::TVec3<f32>*);
extern "C" s32 fn_801545E8(const Actor*);
extern "C" f32 fn_80154744();
extern "C" u8 fn_80154718(const Vec*);
extern "C" s32 fn_801F3D94(Actor*, u8);
extern "C" u32 fn_801545E0(const Actor*);
extern "C" void Actor_PlaySound(Actor*, u32, u32);
extern "C" u8 fn_801545C0(Actor*, f32*, u32);
extern "C" u8 fn_801F305C(Actor*);
static s32 sSpinOrder[4] = { 0, 2, 1, 3 };
static s32 sSpawnStats[7][2] = {
    { 12, 2 }, { 12, 3 }, { 1, 4 }, { 12, 3 }, { 16, 6 }, { 8, 2 }, { 20, 8 },
};
static s32 sWalkAnim[4 * 8] = {
    0,  1,  0,  2,  0,  1,  0,  3,
    6,  7,  6,  8,  6,  7,  6,  9,
    12, 13, 12, 14, 12, 13, 12, 15,
    18, 19, 18, 20, 18, 19, 18, 21,
};
static s32 sWalkWait[8] = { 6, 8, 6, 8, 6, 8, 6, 8 };
static s32 sTurnAnim[4] = { 12, 18, 6, 0 };
static s32 sTurnAnimAlt[4] = { 12, 8, 0, 4 };
static s32 sLookAnim[4 * 4] = {
    0, 4, 0, 5, 6, 10, 6, 11, 12, 16, 12, 17, 18, 22, 18, 23,
};
static s32 sLookDir[4 * 4] = {
    0, 3, 0, 2, 1, 3, 1, 2, 2, 1, 2, 0, 3, 1, 3, 0,
};
static f32 sShieldOffsets[8][2] = {
    { 8.0f, 8.0f },  { -8.0f, 8.0f },  { -12.0f, 6.0f },  { 12.0f, -4.0f },
    { 34.0f, 8.0f }, { -16.0f, 8.0f }, { -12.0f, 32.0f }, { 12.0f, -4.0f },
};
static f32 sShieldBounds[6][4] = {
    { -3.0f, -3.0f, 3.0f, 3.0f },    { -3.0f, -3.0f, 3.0f, 3.0f },
    { -4.0f, -1.0f, 4.0f, 1.0f },    { -1.0f, -2.0f, 1.0f, 4.0f },
    { -12.0f, -6.0f, -10.0f, -4.0f }, { -2.0f, -12.0f, 2.0f, -10.0f },
};
static s32 sHopAnim[9] = { 16, 20, 21, 22, 23, 24, 25, 26, 8 };
static s32 sHopWait[9] = { 4, 4, 4, 20, 2, 2, 2, 2, 4 };
extern const u8 lbl_8049FA30[];
struct SLR1Table {
    s32 dirOrder[4];
    u8 spawnStats[0x38];
    s32 anim[4][8];
    s32 walkWait[8];
    s32 turnAnim[4];
    s32 turnAnimAlt[4];
    s32 lookAnim[4][4];
    s32 lookDir[4][4];
    f32 offsets[8][2];
    f32 bounds[6][4];
    s32 hopAnim[9];
    s32 hopWait[9];
};
extern const f32 lbl_8053D270, lbl_8053D274, lbl_8053D278, lbl_8053D27C, lbl_8053D280, lbl_8053D284, lbl_8053D28C;
extern "C" void fn_801545A4(JGeometry::TVec3<f32>*, const JGeometry::TVec3<f32>*);
extern "C" void fn_80154590(JGeometry::TBox2<f32>*, f32, f32, f32, f32);
extern "C" s32 Actor_FindOverlappingPlayer(Actor*, s32, s32, s32, s32);
struct SLR1HitTags {
    u32 tags[17];
};
extern SLR1HitTags lbl_80465D78;
extern "C" u8 fn_801F2DB4(Actor* actor, u32 a, u32 b, void* tags);
extern "C" u8 fn_80235448(s32 player);
extern "C" f32* GetPlayerPosition(s32 player);
extern "C" s32 ClassifyBamAngleToQuadrant(u32 angle);
extern "C" void fn_801544B4(Actor* actor);
extern "C" s32 fn_8015465C(f32 y, f32 x);
extern "C" u8 fn_80237948(s32, JGeometry::TVec2<f32>*);
extern "C" void fn_80230FD0(s32, u32);
extern "C" u8 fn_801F2B7C(Actor*, s32, s32, s32);
extern "C" u32 fn_80154510(const Actor*);
extern "C" void fn_80154518(JGeometry::TVec3<f32>*, f32, f32, f32);
extern "C" void fn_8015457C(JGeometry::TVec2<f32>*, const JGeometry::TVec2<f32>*);
extern "C" void fn_80154558(JGeometry::TVec2<f32>*, const JGeometry::TVec2<f32>*);
extern "C" void fn_80154528(const JGeometry::TBox2<f32>*, JGeometry::TVec2<f32>*);
extern "C" void Actor_FindNearestPlayer(void* unused, s32 idx, u16* angOut, s32* quadOut, f32* distOut, s32* idxOut, s32 sel, s32 mode);
extern "C" void ApproachClamped(f32* p, f32 target, f32 rate, f32 max);
extern "C" u8 fn_801F23BC(Actor* a, u32 id, const JGeometry::TVec3<f32>* f0C, const JGeometry::TVec3<f32>* f18, const JGeometry::TBox2<f32>* p80, JGeometry::TVec3<f32>* out1, JGeometry::TVec3<f32>* out2, u32 c);
extern "C" u8 fn_80154624(s32 index);
extern "C" f32 fn_801544E4(s16 angle);
extern "C" f32 fn_801544FC(s16 angle);
extern const f32 lbl_8053D290, lbl_8053D294, lbl_8053D298, lbl_8053D29C, lbl_8053D2A0, lbl_8053D2A4;
extern const f32 lbl_8053D2A8, lbl_8053D2AC, lbl_8053D2B4, lbl_8053D2B8, lbl_8053D2BC, lbl_8053D2C0, lbl_8053D2C4, lbl_8053D2C8;
extern "C" f32 fn_8015436C(f32 value);
extern "C" f32 fn_80154378(f32 value);
extern "C" Vec* fn_801544DC(Actor* actor);
extern "C" s32 Player_GetFacingByIndex(s32 player);
extern "C" u8 fn_801F6758(void* pos, s32 room, f32 margin);
extern "C" void detach__5ActorFv(Actor*);
extern "C" s32 fn_80154310(u32 type, u32 owner, const Vec* position, u32 parameter, s32 arg6, s32 arg7);
extern "C" void fn_801544D0(Actor* actor, u32 value);
extern "C" u8 fn_802DEB58(void);
extern "C" s32 fn_801544AC(const Actor* actor);
extern "C" void fn_8015449C(Actor* actor);
extern "C" u32 fn_801544C8(const Actor* actor);
extern "C" void fn_80154490(Actor* actor);
extern "C" s32 fn_801542AC(u32 type, s32 owner, Actor** output, s32 excludedID);
extern const f32 lbl_8053D2CC, lbl_8053D2D0, lbl_8053D2D4, lbl_8053D2D8, lbl_8053D2DC, lbl_8053D2E0, lbl_8053D2E4;
extern "C" void fn_80239914(void* box, s32 room, s32 id);
extern "C" u8 Player_IsEnabled(s32);
extern "C" u8 fn_80230188(s32);
extern "C" u8 fn_8022DCD8(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" u8 fn_8022D534(s32);
extern "C" s32 fn_80154248(u32 type, u32 owner, const Vec* position, u32 parameter);
struct SLR1Point {
    f32 x, y;
};
// fn_801546E8 initialises an unnamed point and hands it back.
typedef JGeometry::TVec2<f32>* (*SLR1PointInit)(const SLR1Point&, f32, f32);
#define SLR1_POINT(x, y) ((SLR1PointInit)fn_801546E8)(SLR1Point(), x, y)
typedef JGeometry::TVec2<f32>* (*Vec2Set)(JGeometry::TVec2<f32>*, f32, f32);
class SLR1 : public Actor {
public:
    /* slot 19 */ virtual s32 fallIntoHole(); /* fn_801535B4 */
};
extern "C" void fn_80150284(Actor* actor)
{
    u8* base = (u8*)actor;
    const SLR1Table* table = (const SLR1Table*)lbl_8049FA30;
    f32 box[4];
    fn_801546F4((JGeometry::TBox2<f32>*)box, (const JGeometry::TBox2<f32>*)(base + 0x80));
    f32 pos2[2];
    fn_801546E8((JGeometry::TVec2<f32>*)pos2, *(f32*)(base + 0xc), *(f32*)(base + 0x10));
    JGeometry::TVec2<f32> v68;
    f32 start[3];
    fn_801546D0((JGeometry::TVec3<f32>*)start, (const JGeometry::TVec3<f32>*)(base + 0xc));
    u16 angle = 0;
    f32 height = lbl_8053D258;
    s32 hit = 0;
    s32 player = -1;
    u8 moved = 0;
    u8 active = 1;
    JGeometry::TVec3<f32> velocity;

    fn_801546BC(&velocity);

    if (*(u16*)(base + 0x94) == 2) {
        if (*(u16*)(base + 0x29c) == 0xffff) {
            f32 p[2];
            u32 room;
            if (fn_80154698()) {
                return;
            }
            room = fn_8015461C(actor);
            *(u16*)(base + 0x29c) = fn_80226998(((Vec2Set)fn_801546E8)((JGeometry::TVec2<f32>*)p, *(f32*)(base + 0xc), *(f32*)(base + 0x10)), room);
            return;
        } else {
            f32 p[2];
            u32 room = fn_8015461C(actor);
            if (*(u16*)(base + 0x29c) == fn_80226998(((Vec2Set)fn_801546E8)((JGeometry::TVec2<f32>*)p, *(f32*)(base + 0xc), *(f32*)(base + 0x10)), room)) {
                return;
            }
            *(s32*)(base + 0x250) = 0x28;
            fn_80154614(actor, 1);
            *(u16*)(base + 0x94) = 0;
        }
    }
    if (*(s32*)(base + 0x230) != 15 && *(s32*)(base + 0x2a4) >= 0) {
        Actor* linked = fn_8015445C(*(s32*)(base + 0x2a4));
        if (linked != 0) {
            *(s32*)(base + 0x27c) = fn_801544C0(linked);
        } else {
            *(s32*)(base + 0x2a4) = -2;
            if (*(s32*)(base + 0x2a8) == 1) {
                ((ItemBase*)actor)->v07();
                return;
            }
        }
    }

    if (*(u16*)(base + 0x94) == 5 || *(u16*)(base + 0x94) == 3) {
        if (*(f32*)(base + 0x14) > lbl_8053D258) {
            if (*(u16*)(base + 0x94) == 5) {
                if (lbl_8053D258 != *(f32*)(base + 0x44)) {
                    *(f32*)(base + 0x44) -= lbl_8053D25C;
                    if (*(f32*)(base + 0x44) < lbl_8053D260) *(f32*)(base + 0x44) = lbl_8053D260;
                }
            } else if (lbl_8053D258 != *(f32*)(base + 0x44)) {
                *(f32*)(base + 0x44) -= lbl_8053D25C;
                if (*(f32*)(base + 0x44) < lbl_8053D264) *(f32*)(base + 0x44) = lbl_8053D264;
            }
            fn_801545F0((JGeometry::TVec3<f32>*)(base + 0xc), (JGeometry::TVec3<f32>*)(base + 0x3c));
            return;
        }
        *(s32*)(base + 0xb0) = 0x12205;
        *(f32*)(base + 0x14) = lbl_8053D258;
        fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
        *(u16*)(base + 0x94) = 0;
    }

    if (*(s32*)(base + 0x2a4) == -2 && *(s32*)(base + 0x230) != 8 && *(s32*)(base + 0x230) != 9 && *(s32*)(base + 0x230) != 10
        && *(s32*)(base + 0x230) != 17 && *(s32*)(base + 0x230) != 18 && *(s32*)(base + 0x230) != 19 && *(s32*)(base + 0x230) != 20) {
        for (s32 i = 0; i < 4; ++i) {
            if (lbl_804BF850[i] == fn_801545E8(actor)) {
                lbl_804BF850[i] = -1;
                *(s32*)(base + 0xbc) = 2;
            }
        }
        *(f32*)(base + 0x28c) = lbl_8053D268 * *(f32*)(base + 0x290) + lbl_8053D26C * fn_80154744();
        *(s32*)(base + 0x230) = 7;
    }

    if (*(u32*)(base + 0x90) == 6 && *(s32*)(base + 0x108) > 0) {
        fn_80154718((const Vec*)(base + 0xc));
        active = 0;
    }
    if (fn_801F3D94(actor, active)) {
        fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
        if (*(s32*)(base + 0x230) != 12 && *(s32*)(base + 0x288) != 1 && *(s32*)(base + 0x288) != 3 && (s32)fn_801545E0(actor) >= 0) {
            Actor_PlaySound(actor, 0x40010, 0);
        }
        if (!((s32 (*)(Actor*))(*(void***)actor)[21])(actor)) {
            fn_801545C0(actor, 0, 0);
        }
        if (*(u32*)(base + 0x90) != 6) *(s32*)(base + 0xbc) = 2;
        if (*(u32*)(base + 0x90) != 6 || *(s32*)(base + 0x108) <= 0) return;
    }

    if (*(s32*)(base + 0x230) != 16 && *(s32*)(base + 0x230) != 9 && *(s32*)(base + 0x230) != 10 && *(s32*)(base + 0x230) != 17
        && *(s32*)(base + 0x230) != 18 && *(s32*)(base + 0x230) != 19 && *(s32*)(base + 0x230) != 20) {
        if (*(s32*)(base + 0x250) == 0 && fn_801F305C(actor)) {
            if (*(u32*)(base + 0x90) == 6) {
                if (*(s32*)(base + 0x108) > 0) fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
            } else if (*(s32*)(base + 0x230) != 4 && *(s32*)(base + 0x230) != 5 && *(s32*)(base + 0x230) != 6 && *(s32*)(base + 0x230) != 16) {
                *(s32*)(base + 0x230) = 4;
            }
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
            for (s32 i = 0; i < 4; ++i) {
                if (lbl_804BF850[i] == fn_801545E8(actor)) {
                    lbl_804BF850[i] = -1;
                    *(s32*)(base + 0xbc) = 2;
                }
            }
            if (*(s32*)(base + 0x284) != 0) {
                if (lbl_8053AB48 == 0) lbl_80539F68 = 0;
                lbl_8053AB48 += 2;
                if (lbl_8053AB48 > 200) lbl_8053AB48 = 200;
            }
            fn_801545C0(actor, 0, 0);
            if (*(u32*)(base + 0x90) != 6 || *(s32*)(base + 0x108) <= 0) return;
        }
        if (*(s32*)(base + 0xd8) == 0 && *(u32*)(base + 0x90) != 2 && *(u32*)(base + 0x90) != 3 && *(u32*)(base + 0x90) != 1 && *(s32*)(base + 0x254) == 0) {
            s32 direction = *(s32*)(base + 0x98);
            s32 pattern = (*(u32*)(base + 0x98) >> 1) & 1;
            if (*(s32*)(base + 0x288) != 1 && *(s32*)(base + 0x288) != 3) {
                if (*(u32*)(base + 0x90) == 5) pattern += 2;
                if (*(u32*)(base + 0x90) == 6) {
                    pattern += 4;
                    direction += 4;
                }
            }
            fn_801545A4((JGeometry::TVec3<f32>*)start, (JGeometry::TVec3<f32>*)(base + 0xc));
            const f32 (*offsets)[2] = table->offsets;
            const f32 (*bounds)[4] = table->bounds;
            *(f32*)(base + 0xc) += offsets[direction][0];
            *(f32*)(base + 0x10) += offsets[direction][1];
            fn_80154590((JGeometry::TBox2<f32>*)(base + 0x60), bounds[pattern][0], bounds[pattern][1],
                         bounds[pattern][2], bounds[pattern][3]);
            for (s32 i = 0; i < 4; ++i) {
                player = Actor_FindOverlappingPlayer(actor, 0, 0, 1, i);
                if (player < 0) continue;
                f32 pos[2];
                f32 nearest[2];
                fn_8015457C((JGeometry::TVec2<f32>*)nearest, ((Vec2Set)fn_801546E8)((JGeometry::TVec2<f32>*)pos, *(f32*)(base + 0xc), *(f32*)(base + 0x10)));
                JGeometry::TVec2<f32> contact;
                f32 bounds[4];
                fn_801546F4((JGeometry::TBox2<f32>*)bounds, (const JGeometry::TBox2<f32>*)(base + 0x60));
                fn_80154558((JGeometry::TVec2<f32>*)(bounds), (const JGeometry::TVec2<f32>*)nearest);
                fn_80154558((JGeometry::TVec2<f32>*)(bounds + 2), (const JGeometry::TVec2<f32>*)nearest);
                fn_80154528((const JGeometry::TBox2<f32>*)bounds, &contact);
                if (fn_80237948(player, &contact)) {
                    fn_80230FD0(player, 0x20002);
                } else if (*(u32*)(base + 0x90) != 6 && (*(u16*)(base + 0x94) < 6 || *(u16*)(base + 0x94) > 9)) {
                    switch (*(s32*)(base + 0x98)) {
                    case 0: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x3c), lbl_8053D270, lbl_8053D258, lbl_8053D258); break;
                    case 1: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x3c), -lbl_8053D270, lbl_8053D258, lbl_8053D258); break;
                    case 2: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x3c), lbl_8053D258, lbl_8053D270, lbl_8053D258); break;
                    case 3: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x3c), lbl_8053D258, -lbl_8053D270, lbl_8053D258); break;
                    }
                    fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
                    *(s32*)(base + 0x254) = 40;
                }
                SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x473, 0, 1, 0, 0, 1, lbl_8053D25C);
                SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x474, 0, 1, 0, 0, 1, lbl_8053D25C);
                break;
            }
            if (*(u32*)(base + 0x90) == 6) {
                fn_801F2B7C(actor, fn_80154510(actor), -1, 3);
            } else {
                fn_801F2B7C(actor, -100, -1, 1);
            }
            fn_801545A4((JGeometry::TVec3<f32>*)(base + 0xc), (JGeometry::TVec3<f32>*)start);
        }
    }
    if (*(u32*)(base + 0x90) == 6 || *(s32*)(base + 0x288) == 3) {
        fn_80154590((JGeometry::TBox2<f32>*)(base + 0x60), lbl_8053D274, lbl_8053D278, lbl_8053D27C, lbl_8053D280);
    } else if (*(s32*)(base + 0x230) != 16) {
        fn_80154590((JGeometry::TBox2<f32>*)(base + 0x60), lbl_8053D284, lbl_8053D274, lbl_8053D280, lbl_8053D288);
    } else {
        fn_80154590((JGeometry::TBox2<f32>*)(base + 0x60), lbl_8053D264, lbl_8053D264, lbl_8053D28C, lbl_8053D28C);
    }
    if (*(s32*)(base + 0x230) == 16 || (u32)(*(s32*)(base + 0x230) - 17) <= 2 || *(s32*)(base + 0x230) == 20) {
        SLR1HitTags tags = lbl_80465D78;
        if (fn_801F2DB4(actor, 'NULL', 'NULL', &tags) && *(u16*)(base + 0x94) >= 6 && *(u16*)(base + 0x94) <= 9
            && *(s32*)(base + 0x2a4) >= 0) {
            Actor* linked = fn_8015445C(*(s32*)(base + 0x2a4));
            if (linked) {
                fn_801544B4(linked);
            }
        }
        for (s32 i = 0; i < 4; ++i) {
            player = Actor_FindOverlappingPlayer(actor, 0, 0, 1, i);
            if (player < 0) continue;
            f32 pos[2];
            f32 nearest[2];
            fn_8015457C((JGeometry::TVec2<f32>*)nearest, ((Vec2Set)fn_801546E8)((JGeometry::TVec2<f32>*)pos, *(f32*)(base + 0xc), *(f32*)(base + 0x10)));
            JGeometry::TVec2<f32> contact;
            f32 bounds[4];
            fn_801546F4((JGeometry::TBox2<f32>*)bounds, (const JGeometry::TBox2<f32>*)(base + 0x60));
            fn_80154558((JGeometry::TVec2<f32>*)(bounds), (const JGeometry::TVec2<f32>*)nearest);
            fn_80154558((JGeometry::TVec2<f32>*)(bounds + 2), (const JGeometry::TVec2<f32>*)nearest);
            fn_80154528((const JGeometry::TBox2<f32>*)bounds, &contact);
            if (fn_80237948(player, &contact)) {
                SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x473, 0, 1, 0, 0, 1, lbl_8053D25C);
                SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x474, 0, 1, 0, 0, 1, lbl_8053D25C);
                Actor_PlaySound(actor, 0x400d1, 0);
                if (*(u16*)(base + 0x94) >= 6 && *(u16*)(base + 0x94) <= 9 && *(s32*)(base + 0x2a4) >= 0) {
                    Actor* linked = fn_8015445C(*(s32*)(base + 0x2a4));
                    if (linked) {
                        fn_801544B4(linked);
                        break;
                    }
                }
            }
        }
    }
    if (*(u32*)(base + 0x90) == 6 && *(s32*)(base + 0x288) != 1 && *(s32*)(base + 0x288) != 3) {
        fn_801F2B7C(actor, fn_80154510(actor), -1, 3);
        for (s32 i = 0; i < 4; ++i) {
            player = Actor_FindOverlappingPlayer(actor, 0, 0, 1, i);
            if (player >= 0 && !fn_80235448(player)) {
                f32 dx = *(f32*)(base + 0xc) - GetPlayerPosition(player)[0];
                f32 dy = *(f32*)(base + 0x10) - GetPlayerPosition(player)[1];
                if (ClassifyBamAngleToQuadrant((u16)fn_8015465C(-dx, -dy)) == *(s32*)(base + 0x98)) {
                    *(s32*)(base + 0x250) = 2;
                    break;
                }
            }
        }
    } else {
        fn_801F2B7C(actor, -100, -1, 1);
    }
    if (*(u32*)(base + 0x90) != 6 && *(s32*)(base + 0x250) == 1) {
        *(s32*)(base + 0xb0) = 0x12205;
    }
    if (*(s32*)(base + 0x230) != 13 && *(s32*)(base + 0x230) != 14) {
        Actor_FindNearestPlayer(actor, fn_801545E8(actor), &angle, &hit, &height, &player, 0, 0);
        if (hit < 0 && (*(s32*)(base + 0x230) == 4 || *(s32*)(base + 0x230) == 5 || *(s32*)(base + 0x230) == 6)) {
            for (s32 i = 0; i < 4; ++i) {
                if (lbl_804BF850[i] == fn_801545E8(actor)) {
                    lbl_804BF850[i] = -1;
                    *(s32*)(base + 0xbc) = 2;
                }
            }
            *(s32*)(base + 0x230) = 1;
        }
        if (fn_80154624(fn_8015461C(actor))) {
            *(f32*)(base + 0x10) -= *(f32*)(base + 0x14);
            *(f32*)(base + 0x14) = lbl_8053D258;
            *(f32*)(base + 0x44) = lbl_8053D258;
            *(f32*)(base + 0x2b0) = lbl_8053D290;
        }
        ApproachClamped((f32*)(base + 0x3c), *(f32*)(base + 0x2ac), lbl_8053D294, lbl_8053D25C);
        ApproachClamped((f32*)(base + 0x40), *(f32*)(base + 0x2b0), lbl_8053D294, lbl_8053D25C);
        if (*(s32*)(base + 0x284) != 0 && player >= 0 && height < lbl_8053D298) {
            s32 me = fn_801545E8(actor);
            s32 owner = lbl_804BF850[player];
            if (owner != me) {
                if (owner >= 0) {
                    if (*(s32*)(base + 0x230) == 6) {
                        *(f32*)(base + 0x2ac) = *(f32*)(base + 0x28c) * fn_801544FC((s16)(angle + 0x7000));
                        *(f32*)(base + 0x2b0) = *(f32*)(base + 0x28c) * fn_801544E4((s16)(angle + 0x7000));
                    }
                } else if (*(s32*)(base + 0x230) == 6 && (s32)fn_801545E0(actor) < 0) {
                    if ((lbl_80539F68 -= lbl_8053AB48) > 0) {
                        *(f32*)(base + 0x2ac) = *(f32*)(base + 0x28c) * fn_801544FC((s16)(angle + 0x7000));
                        *(f32*)(base + 0x2b0) = *(f32*)(base + 0x28c) * fn_801544E4((s16)(angle + 0x7000));
                    } else {
                        if (lbl_804BF850[player] != fn_801545E8(actor)) {
                            if (*(u32*)(base + 0x90) == 2 || *(u32*)(base + 0x90) == 3 || *(u32*)(base + 0x90) == 1) {
                                Actor_PlaySound(actor, 0x40066, 0);
                            } else {
                                Actor_PlaySound(actor, 0x40065, 0);
                            }
                        }
                        lbl_80539F68 = 200;
                        lbl_804BF850[player] = fn_801545E8(actor);
                        *(s32*)(base + 0xbc) = 3;
                    }
                }
            }
        }
        fn_801545F0((JGeometry::TVec3<f32>*)(base + 0xc), (JGeometry::TVec3<f32>*)(base + 0x3c));
        if (*(s32*)(base + 0x230) != 12 && *(s32*)(base + 0x288) != 1 && *(s32*)(base + 0x288) != 3 && (s32)fn_801545E0(actor) >= 0) {
            Actor_PlaySound(actor, 0x40010, 0);
        }
        fn_801546BC(&velocity);
        moved = fn_801545C0(actor, (f32*)&velocity, 0);
    }
    if (*(s32*)(base + 0x254) != 0) {
        ((ItemBase*)actor)->v19();
    }
    switch (*(s32*)(base + 0x230)) {
    case 0:
        fn_80154718((const Vec*)(base + 0xc));
        if (*(s32*)(base + 0x23c) == 0) {
            *(s32*)(base + 0x280) = 0;
            *(s32*)(base + 0x23c) = (s32)(lbl_8053D29C * fn_80154744()) + 150;
            *(s32*)(base + 0x240) = (s32)((f32)(*(s32*)(base + 0x278) & 7) * fn_80154744()) + 20;
            *(f32*)(base + 0x290) = lbl_8053D2A0;
            *(f32*)(base + 0x28c) = lbl_8053D268 * *(f32*)(base + 0x290) + lbl_8053D26C * fn_80154744();
            *(s32*)(base + 0x230) = 6;
            break;
        }
        {
            f32 range = lbl_8053D29C;
            if (*(u32*)(base + 0x90) == 2 || *(u32*)(base + 0x90) == 3 || *(u32*)(base + 0x90) == 1) {
                range = lbl_8053D2A4;
            }
            if (hit == *(s32*)(base + 0x98) && height <= range) {
                JGeometry::TVec3<f32> a;
                JGeometry::TVec3<f32> b;
                if (!fn_801F23BC(actor, *(u32*)(base + 0x4), (const JGeometry::TVec3<f32>*)(base + 0xc),
                                 (const JGeometry::TVec3<f32>*)GetPlayerPosition(player),
                                 (const JGeometry::TBox2<f32>*)(base + 0x80), &a, &b, 0)) {
                    *(f32*)(base + 0x290) = lbl_8053D2A0;
                    *(s32*)(base + 0x230) = 4;
                }
            }
        }
        if (*(s32*)(base + 0x238) == 0) {
            const s32* wait = table->walkWait;
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 7;
            *(s32*)(base + 0x238) = wait[*(s32*)(base + 0x258)];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                if (!(*(s32*)(base + 0x258) & 1)) {
                    *(s32*)(base + 0x238) = 4;
                } else {
                    *(s32*)(base + 0x238) = 6;
                }
            }
        }
        {
            const s32* anim = table->anim[0];
            *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x98) * 8 + *(s32*)(base + 0x258)];
        }
        if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
            *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4 + (*(s32*)(base + 0x258) & 3);
        }
        break;
    case 1:
        if (moved && *(s32*)(base + 0x244) == 0 && (!fn_80154624(fn_8015461C(actor)) || velocity.x != lbl_8053D258)) {
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
            const s32* turn = table->turnAnim;
            *(s32*)(base + 0x238) = 8;
            *(s32*)(base + 0x98) ^= 1;
            *(s32*)(base + 0x274) = turn[*(s32*)(base + 0x98)];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                const s32* turnAlt = table->turnAnimAlt;
                *(s32*)(base + 0x274) = turnAlt[*(s32*)(base + 0x98)];
            }
            *(s32*)(base + 0x230) = 2;
            break;
        }
        if (hit >= 0 && (*(s32*)(base + 0x280) != 0 || *(s32*)(base + 0x270) != 0)) {
            *(s32*)(base + 0x23c) = (s32)(lbl_8053D29C * fn_80154744()) + 150;
            *(s32*)(base + 0x240) = (s32)((f32)(*(s32*)(base + 0x278) & 7) * fn_80154744()) + 20;
            *(f32*)(base + 0x28c) = lbl_8053D268 * *(f32*)(base + 0x290) + lbl_8053D26C * fn_80154744();
            *(s32*)(base + 0x230) = 6;
            *(s32*)(base + 0x280) = 0;
            break;
        }
        if (*(s32*)(base + 0x23c) == 0) {
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
            *(s32*)(base + 0x258) = 0;
            *(s32*)(base + 0x25c) = (s32)(lbl_8053D2A8 * fn_80154744()) + 1;
            *(s32*)(base + 0x238) = 8;
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                *(s32*)(base + 0x238) = (s32)(lbl_8053D2AC * fn_80154744()) + 20;
                *(s32*)(base + 0x25c) = 0;
            }
            *(s32*)(base + 0x230) = 3;
            break;
        }
        if (*(s32*)(base + 0x238) == 0) {
            const s32* wait = table->walkWait;
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 7;
            *(s32*)(base + 0x238) = wait[*(s32*)(base + 0x258)];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                if (!(*(s32*)(base + 0x258) & 1)) {
                    *(s32*)(base + 0x238) = 4;
                } else {
                    *(s32*)(base + 0x238) = 6;
                }
            }
        }
        {
            const s32* anim = table->anim[0];
            *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x98) * 8 + *(s32*)(base + 0x258)];
        }
        if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
            *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4 + (*(s32*)(base + 0x258) & 3);
        }
        {
            f32 range = lbl_8053D29C;
            if (*(u32*)(base + 0x90) == 2 || *(u32*)(base + 0x90) == 3 || *(u32*)(base + 0x90) == 1) {
                range = lbl_8053D2A4;
            }
            if (*(s32*)(base + 0x2a4) >= 0 && *(s32*)(base + 0x27c) == 1) {
                *(s32*)(base + 0x230) = 4;
            }
            if (*(s32*)(base + 0x240) == 0 && hit == *(s32*)(base + 0x98) && height <= range) {
                *(s32*)(base + 0x230) = 4;
            }
        }
        break;
    case 2:
        if (*(s32*)(base + 0x238) == 0) {
            switch (*(s32*)(base + 0x98)) {
            case 0: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), *(f32*)(base + 0x290), lbl_8053D258, lbl_8053D258); break;
            case 1: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), -*(f32*)(base + 0x290), lbl_8053D258, lbl_8053D258); break;
            case 2: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, *(f32*)(base + 0x290), lbl_8053D258); break;
            case 3: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, -*(f32*)(base + 0x290), lbl_8053D258); break;
            }
            *(s32*)(base + 0x258) = 0;
            *(s32*)(base + 0x238) = 20;
            if (*(s32*)(base + 0x23c) < 10) *(s32*)(base + 0x23c) = 10;
            *(s32*)(base + 0x244) = (s32)(lbl_8053D2AC * fn_80154744() + lbl_8053D2AC);
            *(s32*)(base + 0x230) = 1;
        }
        break;
    case 3:
        if (*(s32*)(base + 0x238) == 0) {
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 3;
            *(s32*)(base + 0x238) = 15;
            s32 wait = *(s32*)(base + 0x25c);
            if (wait <= 0) {
                if (!fn_80154624(fn_8015461C(actor))) {
                    if (!(*(s32*)(base + 0x98) & 2)) {
                        if (fn_80154744() < lbl_8053D2B0) {
                            *(s32*)(base + 0x98) = 2;
                        } else {
                            *(s32*)(base + 0x98) = 3;
                        }
                    } else {
                        if (fn_80154744() < lbl_8053D2B0) {
                            *(s32*)(base + 0x98) = 0;
                        } else {
                            *(s32*)(base + 0x98) = 1;
                        }
                    }
                } else {
                    *(s32*)(base + 0x98) &= 1;
                    *(s32*)(base + 0x98) ^= 1;
                }
                switch (*(s32*)(base + 0x98)) {
                case 0: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), *(f32*)(base + 0x290), lbl_8053D258, lbl_8053D258); break;
                case 1: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), -*(f32*)(base + 0x290), lbl_8053D258, lbl_8053D258); break;
                case 2: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, *(f32*)(base + 0x290), lbl_8053D258); break;
                case 3: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, -*(f32*)(base + 0x290), lbl_8053D258); break;
                }
                *(s32*)(base + 0x23c) = (s32)(lbl_8053D2B4 * fn_80154744()) + 50;
                *(s32*)(base + 0x258) = 0;
                *(s32*)(base + 0x238) = 8;
                *(s32*)(base + 0x230) = 1;
            } else if (*(s32*)(base + 0x258) == 0) {
                *(s32*)(base + 0x25c) = wait - 1;
            }
            break;
        }
        if (*(s32*)(base + 0x240) == 0 && height <= lbl_8053D29C) {
            if (*(s32*)(base + 0x288) != 1 && *(s32*)(base + 0x288) != 3) {
                const s32* look = table->lookDir[0];
                if (hit == look[*(s32*)(base + 0x98) * 4 + *(s32*)(base + 0x258)]) {
                    *(s32*)(base + 0x230) = 4;
                }
                const s32* lookAnim = table->lookAnim[0];
                *(s32*)(base + 0x274) = lookAnim[*(s32*)(base + 0x98) * 4 + *(s32*)(base + 0x258)];
            } else {
                *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4;
            }
        }
        break;
    case 4: {
        fn_801545A4((JGeometry::TVec3<f32>*)start, (JGeometry::TVec3<f32>*)(base + 0xc));
        start[1] -= lbl_8053D2B8;
        SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)start, 0x33b, 0, 1, 0, 0, 1, lbl_8053D25C);
        if (*(u32*)(base + 0x90) == 2 || *(u32*)(base + 0x90) == 3 || *(u32*)(base + 0x90) == 1) {
            Actor_PlaySound(actor, 0x40064, 0);
        } else {
            Actor_PlaySound(actor, 0x40063, 0);
        }
        lbl_8053AB44 = 1;
        fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
        *(s32*)(base + 0x238) = 0;
        *(s32*)(base + 0x23c) = 20;
        Actor_PlaySound(actor, 0x40009, 0);
        *(s32*)(base + 0x230) = 5;
        if (*(s32*)(base + 0x2a4) >= 0 && *(s32*)(base + 0x27c) == 1) {
            *(s32*)(base + 0x23c) = 0;
        }
    }
    case 5:
        if (hit != -1) {
            if (!fn_80154624(fn_8015461C(actor))) {
                *(s32*)(base + 0x98) = hit;
            } else if (!(hit & 2)) {
                *(s32*)(base + 0x98) = hit;
            } else if (angle < 0x8000) {
                *(s32*)(base + 0x98) = 0;
            } else {
                *(s32*)(base + 0x98) = 1;
            }
        }
        if (*(s32*)(base + 0x23c) == 0) {
            *(s32*)(base + 0x23c) = (s32)(lbl_8053D2BC * fn_80154744()) + 50;
            *(s32*)(base + 0x240) = (s32)((f32)(*(s32*)(base + 0x278) & 7) * fn_80154744()) + 20;
            if (*(s32*)(base + 0x284) == 0) {
                if (*(u32*)(base + 0x90) == 2 || *(u32*)(base + 0x90) == 3 || *(u32*)(base + 0x90) == 1) {
                    Actor_PlaySound(actor, 0x40066, 0);
                } else {
                    Actor_PlaySound(actor, 0x40065, 0);
                }
            }
            *(f32*)(base + 0x28c) = lbl_8053D268 * *(f32*)(base + 0x290) + lbl_8053D26C * fn_80154744();
            *(s32*)(base + 0x230) = 6;
        }
        break;
    case 6:
        if (*(s32*)(base + 0x2a4) >= 0
            && (*(s32*)(base + 0x27c) == 1
                || (player >= 0
                    && !fn_801F23BC(actor, *(u32*)(base + 0x4), (const JGeometry::TVec3<f32>*)(base + 0xc),
                                    (const JGeometry::TVec3<f32>*)GetPlayerPosition(player),
                                    (const JGeometry::TBox2<f32>*)(base + 0x80), 0, 0, 0)))) {
            *(s32*)(base + 0x23c) = 20;
        }
        if (*(s32*)(base + 0x270) != 0) *(s32*)(base + 0x23c) = 10;
        if (*(s32*)(base + 0x23c) == 0) {
            for (s32 i = 0; i < 4; ++i) {
                if (lbl_804BF850[i] == fn_801545E8(actor)) {
                    lbl_804BF850[i] = -1;
                    *(s32*)(base + 0xbc) = 2;
                }
            }
            if (*(u32*)(base + 0x90) == 6) {
                *(s32*)(base + 0x230) = 11;
                break;
            }
            fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, lbl_8053D258, lbl_8053D258);
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                *(s32*)(base + 0x230) = 19;
                break;
            }
            *(s32*)(base + 0x258) = 0;
            *(s32*)(base + 0x25c) = 0;
            *(s32*)(base + 0x238) = 20;
            *(s32*)(base + 0x23c) = (s32)(lbl_8053D2B4 * fn_80154744()) + 50;
            *(s32*)(base + 0x240) = (s32)((f32)(*(s32*)(base + 0x278) & 7) * fn_80154744()) + 30;
            *(s32*)(base + 0x230) = 1;
            break;
        }
        if (*(s32*)(base + 0x240) != 0) break;
        *(s32*)(base + 0x240) = (s32)((f32)(*(s32*)(base + 0x278) & 7) * fn_80154744()) + 13;
        if (player >= 0) {
            *(u16*)(base + 0x29e) = (s32)((f32)angle + (lbl_8053D2C0 - lbl_8053D2C4 * fn_80154744()));
        }
        if (hit >= 0) {
            if (!fn_80154624(fn_8015461C(actor))) {
                *(s32*)(base + 0x98) = hit;
            } else if (!(hit & 2)) {
                *(s32*)(base + 0x98) = hit;
            } else if (angle < 0x8000) {
                *(s32*)(base + 0x98) = 0;
            } else {
                *(s32*)(base + 0x98) = 1;
            }
        }
        if (*(s32*)(base + 0x2a4) >= 0) {
            Actor* linked = fn_8015445C(*(s32*)(base + 0x2a4));
            if (linked) {
                if (*(s32*)(base + 0x27c) == 1) {
                    *(u16*)(base + 0x2a0) = 0;
                    f32 dx = fn_801544DC(linked)->x - *(f32*)(base + 0xc);
                    f32 dy = fn_801544DC(linked)->y - *(f32*)(base + 0x10);
                    if (fn_80154378(dx * dx + dy * dy) > lbl_8053D2C8) {
                        *(u16*)(base + 0x29e) = fn_8015465C(dx, dy);
                        *(u16*)(base + 0x29e) += (s32)(lbl_8053D2C0 - lbl_8053D2C4 * fn_80154744());
                    }
                } else {
                    *(s32*)(base + 0x240) = (s32)((f32)(*(s32*)(base + 0x278) & 7) * fn_80154744()) + *(s32*)(base + 0x240) + 10;
                }
            }
        }
        if ((*(s32*)(base + 0x2a4) < 0 || *(s32*)(base + 0x27c) != 1) && *(u16*)(base + 0x94) == 4 && player >= 0) {
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
            if (*(u16*)(base + 0x2a0) == 0) *(u16*)(base + 0x2a0) = angle + 0x8000;
            if (!(*(s32*)(base + 0x278) & 1)) {
                *(u16*)(base + 0x2a0) += 0x100;
            } else {
                *(u16*)(base + 0x2a0) -= 0x100;
            }
            if (fn_8015436C((f32)(*(u16*)(base + 0x2a0) - (u16)(DirectionToAngle(Player_GetFacingByIndex(player)) + 0x8000))) < lbl_8053D2C0) {
                height = lbl_8053D258;
                *(u16*)(base + 0x2a0) = angle + 0x8000;
            }
            ApproachClamped((f32*)(base + 0xc), GetPlayerPosition(player)[0] + height * fn_801544FC((s16)*(u16*)(base + 0x2a0)), lbl_8053D26C, lbl_8053D25C);
            ApproachClamped((f32*)(base + 0x10), GetPlayerPosition(player)[1] + height * fn_801544E4((s16)*(u16*)(base + 0x2a0)), lbl_8053D26C, lbl_8053D25C);
            *(s32*)(base + 0x240) = 0;
            break;
        }
        if (*(s32*)(base + 0x254) == 0) {
            *(f32*)(base + 0x2ac) = *(f32*)(base + 0x28c) * fn_801544FC((s16)*(u16*)(base + 0x29e));
            *(f32*)(base + 0x2b0) = *(f32*)(base + 0x28c) * fn_801544E4((s16)*(u16*)(base + 0x29e));
        }
        if (*(s32*)(base + 0x2a4) != -2
            && (*(u32*)(base + 0x90) == 6 || *(u32*)(base + 0x90) == 2 || *(u32*)(base + 0x90) == 3 || *(u32*)(base + 0x90) == 1)
            && *(s32*)(base + 0x2a4) <= 0) {
            if (!(*(s32*)(base + 0x98) & 2)) {
                *(f32*)(base + 0x2b0) *= lbl_8053D2B0;
            } else {
                *(f32*)(base + 0x2ac) *= lbl_8053D2B0;
            }
        }
        break;
    case 7:
        *(s32*)(base + 0x248) = 300;
        *(s32*)(base + 0x24c) = 0;
        *(s32*)(base + 0x230) = 8;
    case 8:
        if (moved) {
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
            *(u16*)(base + 0x29e) = DirectionToAngle(*(u32*)(base + 0x98));
            *(s32*)(base + 0x24c) = 40;
            if (*(s32*)(base + 0x264) == 0) {
                if (fn_80154744() < lbl_8053D2B0) {
                    *(u16*)(base + 0x29e) -= 0x4000;
                } else {
                    *(u16*)(base + 0x29e) += 0x4000;
                }
                *(s32*)(base + 0x264) += 1;
            } else {
                *(s32*)(base + 0x264) = 0;
                *(u16*)(base + 0x29e) += 0x8000;
            }
            *(s32*)(base + 0x238) = 8;
        }
        if (*(s32*)(base + 0x24c) == 0) {
            *(u16*)(base + 0x29e) = angle + 0x8000;
            *(s32*)(base + 0x264) = 0;
        }
        *(s32*)(base + 0x98) = ClassifyBamAngleToQuadrant(*(u16*)(base + 0x29e));
        *(f32*)(base + 0x2ac) = lbl_8053D268 * fn_801544FC((s16)*(u16*)(base + 0x29e));
        *(f32*)(base + 0x2b0) = lbl_8053D268 * fn_801544E4((s16)*(u16*)(base + 0x29e));
        fn_80154558((JGeometry::TVec2<f32>*)box, (JGeometry::TVec2<f32>*)pos2);
        fn_80154558((JGeometry::TVec2<f32>*)(box + 2), (JGeometry::TVec2<f32>*)pos2);
        fn_80154528((JGeometry::TBox2<f32>*)box, &v68);
        if (*(s32*)(base + 0x248) != 0 && !fn_801F6758(base + 0xc, fn_8015461C(actor), lbl_8053D2CC)) break;
        fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
        fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
        *(s32*)(base + 0x238) = 2;
        *(s32*)(base + 0x23c) = 30;
        if (*(s32*)(base + 0x248) == 0) {
            *(s32*)(base + 0x230) = 10;
        } else {
            *(s32*)(base + 0x230) = 9;
        }
        {
            const s32* order = table->dirOrder;
            for (s32 i = 0; i < 4; ++i) {
                if (*(s32*)(base + 0x98) == order[i]) {
                    *(s32*)(base + 0x258) = i;
                    break;
                }
            }
        }
        break;
    case 9:
        if (*(s32*)(base + 0x238) == 0) {
            const s32* order = table->dirOrder;
            const s32* anim = table->anim[0];
            *(s32*)(base + 0x238) = 2;
            *(s32*)(base + 0x98) = order[*(s32*)(base + 0x258)];
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 3;
            *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x98) * 8];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4;
            }
        }
        if (*(s32*)(base + 0x23c) == 0) {
            ApproachClamped((f32*)(base + 0x58), lbl_8053D2D0, lbl_8053D294, lbl_8053D290);
            ApproachClamped((f32*)(base + 0x54), lbl_8053D258, lbl_8053D294, lbl_8053D2D4);
            if (*(f32*)(base + 0x54) < lbl_8053D2D4) {
                detach__5ActorFv(actor);
            }
        }
        break;
    case 10:
        if (*(s32*)(base + 0x238) == 0) {
            const s32* order = table->dirOrder;
            const s32* anim = table->anim[0];
            *(s32*)(base + 0x238) = 2;
            *(s32*)(base + 0x98) = order[*(s32*)(base + 0x258)];
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 3;
            *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x98) * 8];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4;
            }
        }
        if (*(s32*)(base + 0x23c) == 0) {
            fn_80154310('HBMB', fn_8015461C(actor), (const Vec*)(base + 0xc), 7, -1, -1);
            detach__5ActorFv(actor);
        }
        break;
    case 11:
        if (*(s32*)(base + 0x2a4) >= 0 && *(s32*)(base + 0x27c) == 1) {
            *(s32*)(base + 0x230) = 4;
        }
        if (moved || *(s32*)(base + 0x23c) == 0) {
            u8 turn = moved;
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
            *(s32*)(base + 0x23c) = (s32)(lbl_8053D29C * fn_80154744()) + 50;
            if (!moved) {
                if (fn_80154744() < lbl_8053D2A0) {
                    if (hit >= 0) {
                        if (*(s32*)(base + 0x98) == hit) break;
                        if (!fn_80154624(fn_8015461C(actor))) {
                            *(s32*)(base + 0x98) = hit;
                        } else if (!(hit & 2)) {
                            *(s32*)(base + 0x98) = hit;
                        } else if (angle < 0x8000) {
                            *(s32*)(base + 0x98) = 0;
                        } else {
                            *(s32*)(base + 0x98) = 1;
                        }
                    }
                } else {
                    turn = 1;
                }
            }
            if (turn) {
                if (!fn_80154624(fn_8015461C(actor))) {
                    if (!(*(s32*)(base + 0x98) & 2)) {
                        if (fn_80154744() < lbl_8053D2B0) {
                            *(s32*)(base + 0x98) = 2;
                        } else {
                            *(s32*)(base + 0x98) = 3;
                        }
                    } else {
                        if (fn_80154744() < lbl_8053D2B0) {
                            *(s32*)(base + 0x98) = 0;
                        } else {
                            *(s32*)(base + 0x98) = 1;
                        }
                    }
                } else {
                    *(s32*)(base + 0x98) &= 1;
                    *(s32*)(base + 0x98) ^= 1;
                }
                *(s32*)(base + 0x238) = 8;
            }
        }
        switch (*(s32*)(base + 0x98)) {
        case 0: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), *(f32*)(base + 0x290), lbl_8053D258, lbl_8053D258); break;
        case 1: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), -*(f32*)(base + 0x290), lbl_8053D258, lbl_8053D258); break;
        case 2: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, *(f32*)(base + 0x290), lbl_8053D258); break;
        case 3: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, -*(f32*)(base + 0x290), lbl_8053D258); break;
        }
        if (*(s32*)(base + 0x238) == 0) {
            const s32* wait = table->walkWait;
            const s32* anim = table->anim[0];
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 7;
            *(s32*)(base + 0x238) = wait[*(s32*)(base + 0x258)];
            *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x98) * 8 + *(s32*)(base + 0x258)];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                if (!(*(s32*)(base + 0x258) & 1)) {
                    *(s32*)(base + 0x238) = 4;
                } else {
                    *(s32*)(base + 0x238) = 6;
                }
                *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4 + (*(s32*)(base + 0x258) & 3);
            }
        }
        break;
    case 12:
        if ((player >= 0 && height <= lbl_8053D2C8) || lbl_8053AB44 != 0) {
            lbl_8053AB44 = 1;
            fn_80154614(actor, 1);
            *(s32*)(base + 0x230) = 4;
        }
        break;
    case 13:
        fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
        fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
        *(f32*)(base + 0x294) = lbl_8053D258;
        *(s32*)(base + 0x238) = 0;
        *(s32*)(base + 0x23c) = 30;
        *(s32*)(base + 0xb0) = 0;
        *(s32*)(base + 0x108) = 10000;
        *(s32*)(base + 0x230) = 14;
    case 14: {
        fn_801544D0(actor, 0);
        ApproachClamped((f32*)(base + 0xc), *(f32*)(base + 0x2b8), lbl_8053D2D4, lbl_8053D2B0);
        ApproachClamped((f32*)(base + 0x10), *(f32*)(base + 0x2bc), lbl_8053D2D4, lbl_8053D2B0);
        f32 dx = *(f32*)(base + 0xc) - *(f32*)(base + 0x2b8);
        f32 dy = *(f32*)(base + 0x10) - *(f32*)(base + 0x2bc);
        if (*(s32*)(base + 0x23c) == 0 && fn_80154378(dx * dx + dy * dy) < lbl_8053D288) {
            if (*(s32*)(base + 0x274) != 0x18) {
                Actor_PlaySound(actor, 0x4001a, 0);
            }
            *(s32*)(base + 0x274) = 0x18;
            *(f32*)(base + 0x294) += lbl_8053D2D4;
            if (fn_802DEB58() == 1) {
                if (*(f32*)(base + 0x294) > lbl_8053D25C) {
                    SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x2a9, -1, 1, 0, 0, 1, lbl_8053D25C);
                    SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x2aa, -1, 0, 0, 0, 1, lbl_8053D25C);
                    Actor_PlaySound(actor, 0x30047, 0);
                    detach__5ActorFv(actor);
                }
                return;
            }
            *(f32*)(base + 0x298) -= lbl_8053D2D8;
            if (*(f32*)(base + 0x298) < lbl_8053D2D4) {
                if (*(s32*)(base + 0x280) == 1) {
                    SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x2a9, -1, 1, 0, 0, 1, lbl_8053D25C);
                    SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x2aa, -1, 0, 0, 0, 1, lbl_8053D25C);
                    Actor_PlaySound(actor, 0x5005f, 0);
                }
                detach__5ActorFv(actor);
            }
            break;
        }
        if (*(s32*)(base + 0x238) == 0) {
            const s32* wait = table->walkWait;
            const s32* anim = table->anim[0];
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 7;
            *(s32*)(base + 0x238) = (s32)(lbl_8053D2B0 * (f32)wait[*(s32*)(base + 0x258)]);
            *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x98) * 8 + *(s32*)(base + 0x258)];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                if (!(*(s32*)(base + 0x258) & 1)) {
                    *(s32*)(base + 0x238) = 4;
                } else {
                    *(s32*)(base + 0x238) = 6;
                }
                *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4 + (*(s32*)(base + 0x258) & 3);
            }
        }
        break;
    }
    case 15: {
        Actor* list[1024];
        s32 count = fn_801542AC('SLR4', fn_8015461C(actor), list, -1);
        Actor** entry = list;
        for (s32 i = 0; i < count; ++i, ++entry) {
            if (*entry != 0) {
                Actor* other = *entry;
                Actor* slr4 = other;
                if (*(s32*)(base + 0x2a4) == fn_801544AC(slr4)) {
                    fn_8015449C(slr4);
                    *(s32*)(base + 0x2a4) = fn_801545E8(other);
                    if (fn_801544C8(other) == 1 || fn_801544C8(other) == 3) {
                        *(s32*)(base + 0x2a8) = 1;
                    }
                    *(s32*)(base + 0x230) = 1;
                    if (*(u32*)(base + 0x90) == 6) {
                        *(s32*)(base + 0x230) = 11;
                    }
                    if (*(u16*)(base + 0x94) >= 6 && *(u16*)(base + 0x94) <= 9) {
                        *(s32*)(base + 0x230) = 16;
                        fn_80154490(slr4);
                    }
                    if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                        *(s32*)(base + 0x238) = (s32)(lbl_8053D2DC * fn_80154744()) + 60;
                        *(s32*)(base + 0x230) = 17;
                    }
                    if (*(u32*)(base + 0x90) == 1) {
                        *(s32*)(base + 0x230) = 12;
                    }
                    return;
                }
            }
        }
        *(s32*)(base + 0x26c) += 1;
        if (*(s32*)(base + 0x26c) >= 3) {
            *(s32*)(base + 0x25c) = 0;
            *(s32*)(base + 0x2a4) = -1;
            *(u16*)(base + 0x94) = 0;
            *(s32*)(base + 0x230) = 1;
            if (*(u32*)(base + 0x90) == 6) {
                *(s32*)(base + 0x230) = 11;
            }
        }
        break;
    }
    case 16: {
        Actor_PlaySound(actor, 0x4006a, 0);
        if (*(s32*)(base + 0x238) == 0 && *(s32*)(base + 0x27c) != 3) {
            const s32* wait = table->walkWait;
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 7;
            *(s32*)(base + 0x238) = wait[*(s32*)(base + 0x258)];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                if (!(*(s32*)(base + 0x258) & 1)) {
                    *(s32*)(base + 0x238) = 4;
                } else {
                    *(s32*)(base + 0x238) = 6;
                }
            }
        }
        {
            const s32* anim = table->anim[0];
            *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x98) * 8 + *(s32*)(base + 0x258)];
        }
        if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
            *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4 + (*(s32*)(base + 0x258) & 3);
        }
        if (*(s32*)(base + 0x2a4) == -2 || *(s32*)(base + 0x27c) == 2) {
            *(s32*)(base + 0x258) = 0;
            *(s32*)(base + 0x25c) = 0;
            *(s32*)(base + 0x260) = 0;
            *(s32*)(base + 0x238) = 0;
            *(s32*)(base + 0x23c) = 0;
            *(s32*)(base + 0x240) = 0;
            *(s32*)(base + 0x280) = 1;
            if (*(u32*)(base + 0x90) == 6) {
                *(s32*)(base + 0xb0) = 0x62209;
                *(s32*)(base + 0x230) = 11;
            } else if (*(u32*)(base + 0x90) == 1) {
                *(s32*)(base + 0xb0) = 0x12205;
                *(s32*)(base + 0x230) = 12;
            } else {
                *(s32*)(base + 0xb0) = 0x12205;
                *(s32*)(base + 0x230) = 1;
            }
            *(u16*)(base + 0x94) = 0;
            fn_80154614(actor, 1);
            break;
        }
        f32 area[4];
        fn_801546F4((JGeometry::TBox2<f32>*)area, (const JGeometry::TBox2<f32>*)(base + 0x80));
        f32 tmp[2];
        f32 center[2];
        fn_8015457C((JGeometry::TVec2<f32>*)center, ((Vec2Set)fn_801546E8)((JGeometry::TVec2<f32>*)tmp, *(f32*)(base + 0xc), *(f32*)(base + 0x10)));
        fn_80154558((JGeometry::TVec2<f32>*)area, (const JGeometry::TVec2<f32>*)center);
        fn_80154558((JGeometry::TVec2<f32>*)(area + 2), (const JGeometry::TVec2<f32>*)center);
        s32 me = fn_801545E8(actor);
        fn_80239914(area, fn_8015461C(actor), me);
        s32 mode = *(s32*)(base + 0x27c);
        if (mode == 0 && *(s32*)(base + 0x25c) != *(s32*)(base + 0x98)) {
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
            if (*(s32*)(base + 0x268) == 0) {
                *(s32*)(base + 0x268) = 1;
                *(s32*)(base + 0x23c) = 30;
            }
            if (*(s32*)(base + 0x23c) != 0) break;
            if (*(s32*)(base + 0x260) == 0) {
                *(s32*)(base + 0x98) ^= 2;
                *(s32*)(base + 0x260) = 1;
            } else {
                *(s32*)(base + 0x98) = *(s32*)(base + 0x25c);
                *(s32*)(base + 0x260) = 0;
            }
            *(s32*)(base + 0x23c) = 10;
            break;
        }
        if (mode == 1 && (*(s32*)(base + 0x25c) ^ 1) != *(s32*)(base + 0x98)) {
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
            if (*(s32*)(base + 0x268) != 0) {
                *(s32*)(base + 0x268) = 0;
                *(s32*)(base + 0x23c) = 30;
            }
            if (*(s32*)(base + 0x23c) != 0) break;
            if (*(s32*)(base + 0x260) == 0) {
                *(s32*)(base + 0x98) ^= 2;
                *(s32*)(base + 0x260) = 1;
            } else {
                *(s32*)(base + 0x98) = *(s32*)(base + 0x25c) ^ 1;
                *(s32*)(base + 0x260) = 0;
            }
            *(s32*)(base + 0x23c) = 10;
            break;
        }
        if (mode == 3) {
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x2ac));
            fn_801546BC((JGeometry::TVec3<f32>*)(base + 0x3c));
            break;
        }
        switch (*(s32*)(base + 0x98)) {
        case 0: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), *(f32*)(base + 0x290), lbl_8053D258, lbl_8053D258); break;
        case 1: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), -*(f32*)(base + 0x290), lbl_8053D258, lbl_8053D258); break;
        case 2: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, *(f32*)(base + 0x290), lbl_8053D258); break;
        case 3: fn_80154518((JGeometry::TVec3<f32>*)(base + 0x2ac), lbl_8053D258, -*(f32*)(base + 0x290), lbl_8053D258); break;
        }
        break;
    }
    case 17:
        for (s32 i = 0; i < 4; ++i) {
            if (!Player_IsEnabled(i)) continue;
            if (fn_80230188(i)) continue;
            if (fn_8022DCD8(i)) continue;
            s32 room = GetPlayerRoom(i);
            if (fn_8015461C(actor) != room) continue;
            if (fn_8022D534(i)) continue;
            f32 dx = *(f32*)(base + 0xc) - GetPlayerPosition(i)[0];
            f32 dy = *(f32*)(base + 0x10) - GetPlayerPosition(i)[1];
            if (fn_80154378(dx * dx + dy * dy) < lbl_8053D2E0) {
                const s32* wait = table->hopWait;
                const s32* anim = table->hopAnim;
                *(s32*)(base + 0x258) = 0;
                *(s32*)(base + 0x238) = wait[*(s32*)(base + 0x258)];
                *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x258)];
                *(s32*)(base + 0x230) = 18;
                break;
            }
        }
        if (*(s32*)(base + 0x238) == 0) {
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 3;
            if (*(s32*)(base + 0x258) == 0) {
                *(s32*)(base + 0x238) = (s32)(lbl_8053D2DC * fn_80154744()) + 60;
            } else {
                *(s32*)(base + 0x238) = 2;
            }
            *(s32*)(base + 0x274) = *(s32*)(base + 0x258) + 16;
        }
        break;
    case 18:
        if (*(s32*)(base + 0x238) == 0) {
            *(s32*)(base + 0x258) += 1;
            if (*(s32*)(base + 0x258) > 8) {
                *(s32*)(base + 0xb0) = 0x12205;
                *(s32*)(base + 0x258) = 0;
                *(s32*)(base + 0x238) = 0;
                fn_80154614(actor, 1);
                if (*(u32*)(base + 0x90) == 6) {
                    *(s32*)(base + 0xb0) = 0x62209;
                    *(s32*)(base + 0x230) = 11;
                } else {
                    *(s32*)(base + 0xb0) = 0x12205;
                    *(s32*)(base + 0x23c) = 300;
                    *(s32*)(base + 0x23c) += (s32)(lbl_8053D29C * fn_80154744());
                    *(s32*)(base + 0x240) = (s32)((f32)(*(s32*)(base + 0x278) & 7) * fn_80154744()) + 20;
                    *(f32*)(base + 0x28c) = lbl_8053D268 * *(f32*)(base + 0x290) + lbl_8053D26C * fn_80154744();
                    *(s32*)(base + 0x230) = 6;
                }
                if (*(u16*)(base + 0x94) >= 6 && *(u16*)(base + 0x94) <= 9) {
                    *(s32*)(base + 0x230) = 16;
                }
                break;
            }
            {
                const s32* wait = table->hopWait;
                *(s32*)(base + 0x238) = wait[*(s32*)(base + 0x258)];
            }
            {
                const s32* anim = table->hopAnim;
                *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x258)];
            }
        }
        break;
    case 19: {
        const s32* wait = table->hopWait;
        const s32* anim = table->hopAnim;
        *(s32*)(base + 0x258) = 8;
        *(s32*)(base + 0x238) = wait[*(s32*)(base + 0x258)];
        *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x258)];
        fn_80154614(actor, 0);
        *(s32*)(base + 0xb0) = 0xa042004;
        *(s32*)(base + 0x230) = 20;
    }
    case 20:
        if (*(s32*)(base + 0x238) == 0) {
            *(s32*)(base + 0x258) -= 1;
            if (*(s32*)(base + 0x258) < 0) {
                *(s32*)(base + 0x238) = 0;
                *(s32*)(base + 0x258) = 0;
                fn_80154310('HBMB', fn_8015461C(actor), (const Vec*)(base + 0xc), 7, -1, -1);
                detach__5ActorFv(actor);
                if (*(s32*)(base + 0x288) == 1) {
                    fn_80154248('RUPY', fn_8015461C(actor), (const Vec*)(base + 0xc), 0x30000);
                    SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x3d9, 0, 1, 0, 0, 1, lbl_8053D25C);
                } else {
                    fn_80154248('RUPY', fn_8015461C(actor), (const Vec*)(base + 0xc), 0x30004);
                    SpawnParticleEffect(*(u32*)(base + 0x4), (const Vec*)(base + 0xc), 0x3d9, 0, 1, 0, 0, 1, lbl_8053D268);
                }
                *(s32*)(base + 0x288) = 0;
                break;
            }
            {
                const s32* wait = table->hopWait;
                *(s32*)(base + 0x238) = wait[*(s32*)(base + 0x258)];
            }
            {
                const s32* anim = table->hopAnim;
                *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x258)];
            }
        }
        break;
    }
    if (*(s32*)(base + 0x238) > 0) *(s32*)(base + 0x238) -= 1;
    if (*(s32*)(base + 0x23c) > 0) *(s32*)(base + 0x23c) -= 1;
    if (*(s32*)(base + 0x240) > 0) *(s32*)(base + 0x240) -= 1;
    if (*(s32*)(base + 0x244) > 0) *(s32*)(base + 0x244) -= 1;
    if (*(s32*)(base + 0x248) > 0) *(s32*)(base + 0x248) -= 1;
    if (*(s32*)(base + 0x24c) > 0) *(s32*)(base + 0x24c) -= 1;
    if (*(s32*)(base + 0x250) > 0) *(s32*)(base + 0x250) -= 1;
    if (*(s32*)(base + 0x254) > 0) *(s32*)(base + 0x254) -= 1;
    {
        s32 state = *(s32*)(base + 0x230);
        if (state != 14 && ((u32)(state - 4) <= 2 || state == 8) && (!moved || state != 8)
            && *(s32*)(base + 0x238) == 0) {
            const s32* wait = table->walkWait;
            const s32* anim = table->anim[0];
            *(s32*)(base + 0x258) += 1;
            *(s32*)(base + 0x258) &= 7;
            *(s32*)(base + 0x238) = (s32)(lbl_8053D2B0 * (f32)wait[*(s32*)(base + 0x258)]);
            *(s32*)(base + 0x274) = anim[*(s32*)(base + 0x98) * 8 + *(s32*)(base + 0x258)];
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                if (!(*(s32*)(base + 0x258) & 1)) {
                    *(s32*)(base + 0x238) = 4;
                } else {
                    *(s32*)(base + 0x238) = 6;
                }
                *(s32*)(base + 0x274) = *(s32*)(base + 0x98) * 4 + (*(s32*)(base + 0x258) & 3);
            }
        }
    }
}
#pragma opt_propagation reset
extern "C" s32 fn_801535B4(Actor* actor)
{
    char* self = (char*)actor;
    s32 room = *(s32*)(self + 0x4);
    {
        u8* tbl = (u8*)GetAreaManager() + 0x10000;
        if (tbl[room + 0x31DF]) {
            return 0;
        }
    }
    if (*(s32*)(self + 0x230) == 0xE) {
        return 1;
    }
    if (*(f32*)(self + 0x14) > lbl_8053D288) {
        return 0;
    }
    *(f32*)(self + 0x2b8) = *(f32*)(self + 0xc);
    *(f32*)(self + 0x2bc) = *(f32*)(self + 0x10);
    *(f32*)(self + 0x2c0) = *(f32*)(self + 0x14);
    *(f32*)(self + 0x2b8) = (f32)((s32)*(f32*)(self + 0x2b8) & 0xFFF8);
    *(f32*)(self + 0x2bc) = (f32)((s32)*(f32*)(self + 0x2bc) & 0xFFF8);
    s32 angle = (s16)DirectionToAngle(*(u32*)(self + 0x98));
    *(f32*)(self + 0x2b8) = lbl_8053D314 * JMath::sincosTable_.mTable[(u16)angle >> 5].first + *(f32*)(self + 0x2b8);
    angle = (s16)DirectionToAngle(*(u32*)(self + 0x98));
    *(f32*)(self + 0x2bc) = lbl_8053D314 * JMath::sincosTable_.mTable[(u16)angle >> 5].second + *(f32*)(self + 0x2bc);
    s32 k = (u16)getMapCellType(self + 0x2b8, *(s32*)(self + 4));
    if ((u32)(k - 2) <= 1 || k == 0xe) {
        *(s32*)(self + 0x250) = 10000;
        *(s32*)(self + 0x108) = 200;
        *(s32*)(self + 0x280) = 0;
        if (k == 0xe && fn_802DE9A0() == 1) {
            *(s32*)(self + 0x280) = 1;
        }
        *(f32*)(self + 0x44) = lbl_8053D258;
        *(f32*)(self + 0x40) = lbl_8053D258;
        *(f32*)(self + 0x3C) = lbl_8053D258;
        *(f32*)(self + 0x2B4) = lbl_8053D258;
        *(f32*)(self + 0x2B0) = lbl_8053D258;
        *(f32*)(self + 0x2AC) = lbl_8053D258;
        *(s32*)(self + 0xD8) = 0;
        *(s32*)(self + 0xDC) = 0;
        *(s32*)(self + 0x230) = 0xD;
        return 1;
    }
    return 0;
}

#pragma opt_common_subs off
extern "C" Actor* fn_801537A0(Actor* actor, s16 del)
{
    s32 i;
    s32* slot;

    if (actor != NULL) {
        *(void**)actor = lbl_8049FCA0;
        if (*(s32*)((u8*)actor + 0x108) <= 0) {
            s32 mode = *(s32*)((u8*)actor + 0x288);
            if (mode == 1 || mode == 3) {
                if (mode == 1) {
                    Actor_Spawn(GetActorPool(), 0x52555059, *(u32*)((u8*)actor + 0x4), (Vec*)((u8*)actor + 0xC), 0x30004);
                    SpawnParticleEffect(*(u32*)((u8*)actor + 0x4), (Vec*)((u8*)actor + 0xC), 0x3D9, 0, 1, 0, 0, 1, lbl_8053D25C);
                } else {
                    Actor_Spawn(GetActorPool(), 0x52555059, *(u32*)((u8*)actor + 0x4), (Vec*)((u8*)actor + 0xC), 0x30008);
                    SpawnParticleEffect(*(u32*)((u8*)actor + 0x4), (Vec*)((u8*)actor + 0xC), 0x3D9, 0, 1, 0, 0, 1, lbl_8053D268);
                }
            }
        }
        {
            s32 id = *(s32*)((u8*)actor + 0x2A4);
            if (id >= 0) {
                Actor* target = ActorPool_GetByHandle(GetActorPool(), id);
                if (target != NULL) {
                    *(s32*)((u8*)target + 0x290) = -1;
                }
            }
        }
        slot = lbl_804BF850;
        for (i = 0; i < 4; i++) {
            if (*slot == *(s32*)((u8*)actor + 0x198)) {
                *slot = -1;
            }
            slot++;
        }
        __dt__5ActorFv(actor, 0);
        if (del > 0) {
            __dl__FPv(actor);
        }
    }
    return actor;
}
#pragma opt_common_subs reset
extern "C" void fn_8015394C(Actor* actor)
{
    s32 i;
    s32* slot;
    u16 state;

    lbl_8053AB44 = 1;
    *(s32*)((u8*)actor + 0xB8) = 1;
    if (*(s32*)((u8*)actor + 0x108) <= 0) {
        s32 id = *(s32*)((u8*)actor + 0x2A4);
        if (id >= 0) {
            Actor* target = ActorPool_GetByHandle(GetActorPool(), id);
            if (target != NULL) {
                *(s32*)((u8*)target + 0x290) = -1;
            }
        }
    }
    state = *(u16*)((u8*)actor + 0x94);
    if (state >= 6 && state <= 9) {
        s32 id = *(s32*)((u8*)actor + 0x2A4);
        if (id >= 0) {
            Actor* target = ActorPool_GetByHandle(GetActorPool(), id);
            if (target != NULL) {
                *(s32*)((u8*)target + 0x290) = -1;
            }
        }
    }
    slot = lbl_804BF850;
    for (i = 0; i < 4; i++) {
        if (*slot == *(s32*)((u8*)actor + 0x198)) {
            *slot = -1;
            *(s32*)((u8*)actor + 0xBC) = 2;
        }
        slot++;
    }
    if (*(s32*)((u8*)actor + 0x284) != 0) {
        if (lbl_8053AB48 == 0) {
            lbl_80539F68 = 0;
        }
        lbl_8053AB48 += 2;
        if (lbl_8053AB48 > 200) {
            lbl_8053AB48 = 200;
        }
    }
}

extern const f32 lbl_8053D264;
extern const f32 lbl_8053D284;
extern const f32 lbl_8053D28C;
extern const f32 lbl_8053D2A0;
extern const f32 lbl_8053D318;
extern const f32 lbl_8053D31C;
extern const f32 lbl_8053D26C;
extern const f32 lbl_8053D2C8;
extern const f32 lbl_8053D324;
extern const f32 lbl_8053D2D4;
extern const f32 lbl_8053D260;
extern const f32 lbl_8053D320;
extern const f32 lbl_8053D2DC;
extern const f32 lbl_8053D274;
extern const f32 lbl_8053D27C;
extern const f32 lbl_8053D328;
extern u8 lbl_8049FA40[];
extern u8 lbl_8049FA78[];
extern s32 lbl_8053AB40;
extern u8 lbl_80529DEC[];
extern "C" void fn_80153AA4(Actor* actor)
{
    u8* base = (u8*)actor;
    s32 room;
    s32 m90;
    f32 x18;
    f32 x14;
    f32 x10;
    f32 x0c;
    f32 x08;

    *(f32*)(base + 0x60) = lbl_8053D264;
    *(f32*)(base + 0x64) = lbl_8053D284;
    *(f32*)(base + 0x68) = lbl_8053D28C;
    *(f32*)(base + 0x6c) = lbl_8053D28C;
    *(f32*)(base + 0x70) = lbl_8053D264;
    *(f32*)(base + 0x74) = lbl_8053D264;
    *(f32*)(base + 0x78) = lbl_8053D28C;
    *(f32*)(base + 0x7c) = lbl_8053D28C;
    *(f32*)(base + 0x80) = lbl_8053D264;
    *(f32*)(base + 0x84) = lbl_8053D264;
    *(f32*)(base + 0x88) = lbl_8053D28C;
    *(f32*)(base + 0x8c) = lbl_8053D28C;
    *(u16*)(base + 0x94) = (*(u32*)(base + 0x90) >> 16) & 0xf;
    *(s32*)(base + 0x288) = (*(u32*)(base + 0x90) >> 20) & 0xf;
    *(s32*)(base + 0x280) = 0;
    if (*(u32*)(base + 0x90) & 0x100) {
        *(s32*)(base + 0x280) = 1;
    }
    lbl_804BF850[0] = -1;
    lbl_804BF850[1] = -1;
    lbl_804BF850[2] = -1;
    lbl_804BF850[3] = -1;
    lbl_80539F68 = 200;
    lbl_8053AB48 = 0;
    *(s32*)(base + 0x284) = 0;
    if (!(*(u32*)(base + 0x90) & 0x1000)) {
        *(s32*)(base + 0x284) = 1;
    }
    *(u32*)(base + 0x2a4) = *(u32*)(base + 0x90) >> 24;
    *(s32*)(base + 0x2a8) = 0;
    if (*(s32*)(base + 0x2a4) == 0) {
        *(s32*)(base + 0x2a4) = -1;
    }
    *(s32*)(base + 0x258) = 0;
    *(s32*)(base + 0x25c) = 0;
    *(s32*)(base + 0x260) = 0;
    *(s32*)(base + 0x264) = 0;
    *(s32*)(base + 0x268) = 0;
    *(s32*)(base + 0x26c) = 0;
    *(s32*)(base + 0x270) = 0;
    *(s32*)(base + 0x238) = 0;
    *(s32*)(base + 0x23c) = 0;
    *(s32*)(base + 0x240) = 0;
    *(s32*)(base + 0x244) = 0;
    *(s32*)(base + 0x248) = 0;
    *(s32*)(base + 0x24c) = 0;
    *(s32*)(base + 0x250) = 0;
    *(s32*)(base + 0x254) = 0;
    *(u8*)(base + 0x234) = 5;
    *(s32*)(base + 0x274) = 0;
    *(f32*)(base + 0x294) = lbl_8053D258;
    *(f32*)(base + 0x298) = lbl_8053D25C;
    *(f32*)(base + 0x290) = lbl_8053D2A0;
    *(s32*)(base + 0x27c) = 0;
    *(s16*)(base + 0x29e) = 0;
    if (*(u16*)(base + 0x94) == 1) {
        *(f32*)(base + 0x290) = lbl_8053D318;
    }

    {
        u8* rng = lbl_8053AAF8;
        u32 bits;
        *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
        x18 = *(f32*)&bits;
        *(f32*)(base + 0x28c) = lbl_8053D268 * *(f32*)(base + 0x290) + lbl_8053D26C * (x18 - lbl_8053D25C);
    }
    *(f32*)(base + 0x2b4) = lbl_8053D258;
    *(f32*)(base + 0x2b0) = lbl_8053D258;
    *(f32*)(base + 0x2ac) = lbl_8053D258;
    {
        u8* rng = lbl_8053AAF8;
        u32 bits;
        *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
        x14 = *(f32*)&bits;
        *(s32*)(base + 0x98) = (s32)(lbl_8053D31C * (x14 - lbl_8053D25C)) & 3;
    }

    room = *(s32*)(base + 0x4);
    {
        u8* tbl = (u8*)GetAreaManager() + 0x10000;
        if (tbl[room + 0x31DF]) {
            *(s32*)(base + 0x98) = *(s32*)(base + 0x98) & 1;
        }
    }
    *(s32*)(base + 0x238) = 8;
    *(s32*)(base + 0x278) = lbl_8053AB40;
    lbl_8053AB40 = lbl_8053AB40 + 1;
    *(u16*)(base + 0x29c) = 0xffff;
    *(s32*)(base + 0xb0) = 0x12205;
    *(s32*)(base + 0xbc) = 2;
    *(s32*)(base + 0x90) = *(s32*)(base + 0x90) & 7;
    *(s16*)(base + 0x2a0) = 0;
    *(s32*)(base + 0x190) = 4;
    *(s32*)(base + 0x108) = *(s32*)(lbl_8049FA40 + (*(s32*)(base + 0x90) << 3));
    *(u8*)(base + 0x234) = (u8)*(s32*)(lbl_8049FA40 + (*(s32*)(base + 0x90) << 3) + 4);
    *(s32*)(base + 0xb8) = 1;

    if (*(u16*)(base + 0x94) == 2 || *(u16*)(base + 0x94) == 5 || *(u16*)(base + 0x94) == 3) {
        *(s32*)(base + 0xb0) = 0;
        *(s32*)(base + 0xb8) = 0;
        *(s32*)(base + 0x98) = 2;
        *(s32*)(base + 0x274) = *(s32*)(lbl_8049FA78 + (*(s32*)(base + 0x98) << 5));
    }
    m90 = *(s32*)(base + 0x90);
    if ((u32)m90 == 2) {
        goto lab_s5;
    }
    if ((u32)m90 == 3) {
        goto lab_s5;
    }
    if ((u32)m90 == 1) {
        goto lab_s5;
    }
    goto lab_after5;
lab_s5:
    *(s32*)(base + 0x190) = 5;
lab_after5:

    m90 = *(s32*)(base + 0x90);
    if (m90 < 4) {
        if (m90 == 1) {
            goto lab_m1;
        }
        if (m90 >= 1) {
            goto lab_230;
        }
        if (m90 >= 0) {
            goto lab_0x62209;
        }
        goto lab_230;
    } else {
        if (m90 == 6) {
            goto lab_m6;
        }
        if (m90 >= 6) {
            goto lab_230;
        }
        goto lab_0x62209;
    }

lab_m6:
    {
        u8* rng = lbl_8053AAF8;
        u32 bits;
        *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
        bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
        x10 = *(f32*)&bits;
        *(f32*)(base + 0x28c) = lbl_8053D26C * (x10 - lbl_8053D25C) + *(f32*)(base + 0x290);
    }
    *(s32*)(base + 0xbc) = 3;
    *(s32*)(base + 0xc0) = 3;
    *(s32*)(base + 0x284) = 0;
    *(f32*)(base + 0x54) = lbl_8053D268;
    *(f32*)(base + 0x58) = lbl_8053D268;
    *(f32*)(base + 0x5c) = lbl_8053D268;
    *(s32*)(base + 0x190) = 6;
    *(s32*)(base + 0xb0) = 0x62209;
    *(f32*)(base + 0x70) = lbl_8053D260;
    *(f32*)(base + 0x74) = lbl_8053D264;
    *(f32*)(base + 0x78) = lbl_8053D320;
    *(f32*)(base + 0x7c) = lbl_8053D320;
    *(s32*)(base + 0x230) = 0xb;
    goto lab_1449c;

lab_m1:
    *(s32*)(base + 0xb8) = 0;
    *(s32*)(base + 0x98) = 2;
    *(s32*)(base + 0x274) = 0xc;
    lbl_8053AB44 = 0;
    *(s32*)(base + 0x230) = 0xc;
    goto lab_1449c;

lab_0x62209:
    *(s32*)(base + 0xb0) = 0x62209;
lab_230:
    *(s32*)(base + 0x230) = 1;
    if (*(s32*)(lbl_80529DEC + SHARED_STAGE) == 0 && *(s32*)(lbl_80529DEC + SHARED_STAGE_PART) == 0 &&
        *(s32*)((u8*)GetAreaManager() + 0x18) == 2 && *(s32*)((u8*)GetAreaManager() + 0x14) == 2) {
        if ((s32)(lbl_8053D2D4 * *(f32*)(base + 0xc)) == 0x68 &&
            (s32)(lbl_8053D2D4 * *(f32*)(base + 0x10)) == 0x57) {
            u8* rng = lbl_8053AAF8;
            u32 bits;
            *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
            x08 = *(f32*)&bits;
            *(s32*)(base + 0x23c) = (s32)(lbl_8053D2C8 * (x08 - lbl_8053D25C)) + 0x6e;
            *(f32*)(base + 0x290) = lbl_8053D324;
            *(s32*)(base + 0x98) = 0;
            switch (*(s32*)(base + 0x98)) {
            case 0: {
                f32 v = *(f32*)(base + 0x290);
                *(f32*)(base + 0x2ac) = v;
                *(f32*)(base + 0x2b0) = lbl_8053D258;
                *(f32*)(base + 0x2b4) = lbl_8053D258;
                break;
            }
            case 1: {
                f32 v = *(f32*)(base + 0x290);
                *(f32*)(base + 0x2ac) = -v;
                *(f32*)(base + 0x2b0) = lbl_8053D258;
                *(f32*)(base + 0x2b4) = lbl_8053D258;
                break;
            }
            case 2: {
                f32 v = *(f32*)(base + 0x290);
                *(f32*)(base + 0x2ac) = lbl_8053D258;
                *(f32*)(base + 0x2b0) = v;
                *(f32*)(base + 0x2b4) = lbl_8053D258;
                break;
            }
            case 3: {
                f32 v = -*(f32*)(base + 0x290);
                *(f32*)(base + 0x2ac) = lbl_8053D258;
                *(f32*)(base + 0x2b0) = v;
                *(f32*)(base + 0x2b4) = lbl_8053D258;
                break;
            }
            }
            *(f32*)(base + 0x10) = *(f32*)(base + 0x10) - lbl_8053D328;
            *(s32*)(base + 0x230) = 0;
            goto lab_1449c;
        }
        *(s32*)(base + 0x270) = 1;
    }

lab_1449c:
    if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
        *(f32*)(base + 0x70) = lbl_8053D264;
        *(f32*)(base + 0x74) = lbl_8053D264;
        *(f32*)(base + 0x78) = lbl_8053D28C;
        *(f32*)(base + 0x7c) = lbl_8053D28C;
        if (*(s32*)(base + 0x288) == 3) {
            *(f32*)(base + 0x70) = lbl_8053D260;
            *(f32*)(base + 0x74) = lbl_8053D264;
            *(f32*)(base + 0x78) = lbl_8053D320;
            *(f32*)(base + 0x7c) = lbl_8053D320;
            *(f32*)(base + 0x54) = lbl_8053D268;
            *(f32*)(base + 0x58) = lbl_8053D268;
            *(f32*)(base + 0x5c) = lbl_8053D268;
        }
        *(u32*)(base + 0xb0) = 0xa042004;
        *(u8*)(base + 0x234) = 2;
        *(s32*)(base + 0xb8) = 0;
        *(s32*)(base + 0x18c) = 0;
        {
            u8* rng = lbl_8053AAF8;
            u32 bits;
            *(u32*)(rng + GAME_RNG_SEED) = *(u32*)(rng + GAME_RNG_SEED) * 0x19660d + 0x3c6ef35f;
            bits = (*(u32*)(rng + GAME_RNG_SEED) >> 9) | 0x3f800000;
            x0c = *(f32*)&bits;
            *(s32*)(base + 0x238) = (s32)(lbl_8053D2DC * (x0c - lbl_8053D25C)) + 0x3c;
        }
        *(s32*)(base + 0x274) = 0x10;
        *(s32*)(base + 0x230) = 0x11;
    }
    if (*(s32*)(base + 0x2a4) >= 0) {
        if (*(u16*)(base + 0x94) >= 6 && *(u16*)(base + 0x94) <= 9) {
            *(u32*)(base + 0xb0) = 0xa040004;
            *(s32*)(base + 0x98) = *(u16*)(base + 0x94) - 6;
            *(s32*)(base + 0x25c) = *(s32*)(base + 0x98);
            *(s32*)(base + 0x274) = *(s32*)(lbl_8049FA78 + (((*(s32*)(base + 0x98) << 3) + *(s32*)(base + 0x258)) << 2));
            if (*(s32*)(base + 0x288) == 1 || *(s32*)(base + 0x288) == 3) {
                *(s32*)(base + 0x274) = (*(s32*)(base + 0x98) << 2) + (*(s32*)(base + 0x258) & 3);
            }
            *(f32*)(base + 0x80) = lbl_8053D274;
            *(f32*)(base + 0x84) = lbl_8053D274;
            *(f32*)(base + 0x88) = lbl_8053D27C;
            *(f32*)(base + 0x8c) = lbl_8053D27C;
            *(s32*)(base + 0xb8) = 0;
        }
        *(s32*)(base + 0x230) = 0xf;
    }
}

extern "C" s32 fn_80154248(u32 type, u32 owner, const Vec* position, u32 parameter)
{
    return Actor_Spawn(GetActorPool(), type, owner, position, parameter);
}

extern "C" s32 fn_801542AC(u32 type, s32 owner, Actor** output, s32 excludedID)
{
    return fn_801F7818(GetActorPool(), type, owner, output, excludedID);
}

extern "C" s32 fn_80154310(u32 type, u32 owner, const Vec* position, u32 parameter,
                          s32 arg6, s32 arg7)
{
    return Actor_CreateByID(GetActorPool(), type, owner, position, parameter, arg6, arg7);
}

extern "C" f32 fn_8015436C(f32 value)
{
    f64 result = __fabs((f64)value);
    return (f32)result;
}

extern "C" f32 fn_80154378(f32 value)
{
    if (value > lbl_8053D258) {
        f64 guess = __frsqrte(value);
        guess = lbl_8053D2F8 * guess * (lbl_8053D300 - guess * guess * value);
        guess = lbl_8053D2F8 * guess * (lbl_8053D300 - guess * guess * value);
        guess = lbl_8053D2F8 * guess * (lbl_8053D300 - guess * guess * value);
        return value * guess;
    } else if (value < lbl_8053D308) {
        return NAN;
    } else if (isnan(value)) {
        return NAN;
    }
    return value;
}

extern "C" Actor* fn_8015445C(s32 id)
{
    return ActorPool_GetByHandle(GetActorPool(), id);
}

extern "C" void fn_80154490(Actor* actor)
{
    *((u8*)actor + 0x2A5) = 1;
}

extern "C" void fn_8015449C(Actor* actor)
{
    ++*(u32*)((u8*)actor + 0x290);
}

extern "C" s32 fn_801544AC(const Actor* actor)
{
    return *(const s32*)((const u8*)actor + 0x28C);
}

extern "C" void fn_801544B4(Actor* actor)
{
    *(s32*)((u8*)actor + 0x290) = -1;
}

extern "C" s32 fn_801544C0(const Actor* actor)
{
    return *(const s32*)((const u8*)actor + 0x288);
}

extern "C" u32 fn_801544C8(const Actor* actor)
{
    return *(const u32*)((const u8*)actor + 0x90);
}

extern "C" void fn_801544D0(Actor* actor, u32 value)
{
    *(u32*)((u8*)actor + 0xD8) = value;
    *(u32*)((u8*)actor + 0xDC) = value;
}

extern "C" Vec* fn_801544DC(Actor* actor)
{
    return (Vec*)((u8*)actor + 0xC);
}

// Direct accesses keep these small wrappers in retail emission order.
extern "C" f32 fn_801544E4(s16 angle)
{
    return JMath::sincosTable_.mTable[(u16)angle >> 5].second;
}

extern "C" f32 fn_801544FC(s16 angle)
{
    return JMath::sincosTable_.mTable[(u16)angle >> 5].first;
}

extern "C" u32 fn_80154510(const Actor* actor)
{
    return *(const u32*)((const u8*)actor + 0x114);
}

extern "C" void fn_80154518(JGeometry::TVec3<f32>* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

extern "C" void fn_80154528(const JGeometry::TBox2<f32>* box,
                           JGeometry::TVec2<f32>* center)
{
    center->x = lbl_8053D2B0 * (box->i.x - box->f.x) + box->f.x;
    center->y = lbl_8053D2B0 * (box->i.y - box->f.y) + box->f.y;
}

extern "C" void fn_80154558(JGeometry::TVec2<f32>* vector,
                           const JGeometry::TVec2<f32>* other)
{
    vector->add(*other);
}

extern "C" void fn_8015457C(JGeometry::TVec2<f32>* vector,
                           const JGeometry::TVec2<f32>* other)
{
    vector->x = other->x;
    vector->y = other->y;
}

extern "C" void fn_80154590(JGeometry::TBox2<f32>* box, f32 x0, f32 y0, f32 x1, f32 y1)
{
    box->i.x = x0;
    box->i.y = y0;
    box->f.x = x1;
    box->f.y = y1;
}

extern "C" void fn_801545A4(JGeometry::TVec3<f32>* vector,
                           const JGeometry::TVec3<f32>* other)
{
    vector->x = other->x;
    vector->y = other->y;
    vector->z = other->z;
}

extern "C" u8 fn_801545C0(Actor* actor, f32* output, u32 flags)
{
    return fn_801F2618(actor, output, flags);
}

extern "C" u32 fn_801545E0(const Actor* actor)
{
    return *(const u32*)((const u8*)actor + 0x9C);
}

extern "C" s32 fn_801545E8(const Actor* actor)
{
    return *(const s32*)((const u8*)actor + 0x198);
}

extern "C" void fn_801545F0(JGeometry::TVec3<f32>* vector,
                           const JGeometry::TVec3<f32>* other)
{
    vector->add(*other);
}

extern "C" void fn_80154614(Actor* actor, u32 value)
{
    *(u32*)((u8*)actor + 0xB8) = value;
}

extern "C" u32 fn_8015461C(const Actor* actor)
{
    return *(const u32*)((const u8*)actor + 4);
}

extern "C" u8 fn_80154624(s32 index)
{
    u8* base = (u8*)GetAreaManager();
    return base[0x131DF + index];
}

extern "C" s32 fn_8015465C(f32 y, f32 x)
{
    f32 result = JMath::atanTable_.atan2_(y, x);
    return (s32)(result * lbl_8053D310);
}

extern "C" u8 fn_80154698()
{
    return fn_802DCD0C(GetAreaManager());
}

extern "C" void fn_801546BC(JGeometry::TVec3<f32>* vector)
{
    vector->x = vector->y = vector->z = lbl_8053D258;
}

extern "C" void fn_801546D0(JGeometry::TVec3<f32>* vector,
                           const JGeometry::TVec3<f32>* other)
{
    JGeometry::setTVec3f(&other->x, &vector->x);
}

#pragma dont_inline on
#pragma force_active on
template <>
JGeometry::TVec2<f32>::TVec2() {
}
#pragma force_active reset
#pragma dont_inline reset

extern "C" void fn_801546E8(JGeometry::TVec2<f32>* vector, f32 x, f32 y)
{
    vector->x = x;
    vector->y = y;
}

extern "C" void fn_801546F4(JGeometry::TBox2<f32>* box,
                           const JGeometry::TBox2<f32>* other)
{
    box->i.x = other->i.x;
    box->i.y = other->i.y;
    box->f.x = other->f.x;
    box->f.y = other->f.y;
}

extern "C" u8 fn_80154718(const Vec* position)
{
    return fn_8030C210(*(void**)(lbl_8053AB10 + 0x24), position);
}

extern "C" f32 fn_80154744()
{
    JMath::TRandom_fast_* random = (JMath::TRandom_fast_*)(lbl_8053AAF8 + GAME_RNG_SEED);
    union {
        u32 bits;
        f32 value;
    } result;
    result.bits = (random->get_bit32() >> 9) | 0x3F800000;
    return result.value - lbl_8053D25C;
}

#include "JSystem/JAudio/JASFakeMatchFSA.h"
