#define Vec SDKVec
#define PSVECMag SDK_PSVECMag
#define PSMTXScale SDK_PSMTXScale
#define PSMTXConcat SDK_PSMTXConcat
#define PSMTXIdentity SDK_PSMTXIdentity
#include "Game/RegionalOffsets.h"
#include "JSystem/JGeometry/Vec.h"
#undef PSMTXIdentity
#undef PSMTXConcat
#undef PSMTXScale
#undef PSVECMag
#undef Vec
#include "Game/Actor.h"
#include "JSystem/JGeometry/Box.h"
#include "Game/ItemBase.h"
#include "Game/ActorDrawRec.h"
#include "Game/SpriteDrawParam.h"
#include "JSystem/JMath/JMath.h"
#include "JSystem/JGeometry/Util.h"
#include "std/math.h"
struct JMathSinCos { f32 sin; f32 cos; };
static inline f32 fn_801EEC98_sqrt(f32 mag)
{
    static const f64 _half = .5;
    static const f64 _three = 3.0;
    if (mag > 0.0f) {
        f64 tmpd = __frsqrte(mag);
        tmpd = tmpd * _half * (_three - (mag * (tmpd * tmpd)));
        tmpd = tmpd * _half * (_three - (mag * (tmpd * tmpd)));
        tmpd = tmpd * _half * (_three - (mag * (tmpd * tmpd)));
        return mag * tmpd;
    } else if (mag < 0.0) {
        return *(f32*)__float_nan;
    } else if (fpclassify(mag) == 1) {
        return *(f32*)__float_nan;
    } else {
        return mag;
    }
}
extern "C" const JMathSinCos sincosTable___5JMath[];


struct UnkBlob44 { u32 w[0x11]; };
extern "C" UnkBlob44 lbl_80469FC8;



class EffResMgr {
public:
    virtual void e0();
    virtual void e1();
    virtual void e2();
    virtual void e3();
    virtual u32 load(u32 a, void* b);
};

struct Rec {
    /* 0x00 */ u32 w00;
    /* 0x04 */ u32 w04;
    /* 0x08 */ u32 w08;
    /* 0x0c */ u32 w0c;
    /* 0x10 */ u32 w10;
    /* 0x14 */ u32 w14;
    /* 0x18 */ u32 w18;
    /* 0x1c */ u8  b1c;
    /* 0x1d */ u8  b1d;
    /* 0x1e */ u8  b1e;
    /* 0x1f */ u8  b1f;
    /* 0x20 */ u8  b20;
    /* 0x21 */ u8  b21;
    /* 0x22 */ u8  b22;
    /* 0x23 */ u8  b23;
    /* 0x24 */ u8  b24;
    /* 0x25 */ u8  b25;
    /* 0x26 */ u8  b26;
    /* 0x28 */ u32 w28;
    /* 0x2c */ u8  b2c;
    /* 0x2d */ u8  b2d;
    /* 0x2e */ u8  b2e;
    /* 0x30 */ u32 w30;
    /* 0x34 */ u32 w34;
    /* 0x38 */ u32 w38;
};

extern "C" {
void* GetAreaManager();                        /* returns the area/actor manager */
void fn_802D766C(void* mgr, u8 a, u32 b);
void fn_802D7704(void* mgr, s32 a, u8 b, u32 c);
void fn_802D7E04(void* mgr, u32 kind);
void* isRoomSwitchSet(void* mgr, u32 kind);
void setRoomSwitch(void* mgr, u32 kind, u32 a, u32 b);
u8 Tile_IsBlockedAt(f32* b, int a, int c);
void* fn_8020D58C();
u8 fn_8020D6AC(void* entry, int a, f32* b, s32 d, int e);
void fn_801CB71C(void* a, void* b, int c, int d);
extern void* gGameContext;
void forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(void* a, void* p);
void* GetParticleSystem();
void* GetActorPool();
void fn_801F8448(void* mgr, Actor* a);
extern "C" void __construct_array(void* node, void (*cb)(), int c, int d, int e);
void fn_8003B2CC();
void fn_801EAD68(void* sub);
void fn_801F7F58(void* mgr, Actor* a, u32 b, u32 c, f32 d);
int GetPlayerRoom(u32 x);
void fn_801F84C4(void* mgr, Actor* a);
u32 fn_801F2DB4(Actor* a, u32 b, u32 c, void* buf);
s32 fn_801F82CC(void* mgr, Actor* a, u8 c, f32 f);
Actor* ActorPool_GetByHandle(void* mgr, s32 idx);
void fn_801CB538(u32 id, void* p, u32 a, u32 b);
u8 fn_801EAC54(void* sub, s32 v);
s32 SpawnParticleEffect(u32 id, void* p, f32 f, u32 a, u32 b, u32 c, u32 d, u32 e, u32 g);
extern const f32 lbl_8053F774;
void Actor_PlaySound(Actor* a, u32 code, u32 z);
s32 Actor_FindOverlappingPlayer(const Actor* a, f32* b, u32* c, u32 e, s32 d);
void* GetPlayerPosition(u32 i);
u32 fn_8023B6CC(u32 i);
u32 Actor_ApplyHit(Actor* a, u32 x, void* p, u32 d, u32 buf, u32 i);
void Area_TvToGbaPos(void* src, f32* dst);
typedef int RoomId; // an actor's room (Actor::field_04), as Actor::v18 takes it
u8 Actor_SweepTerrainCollision(Actor* a, RoomId id, const JGeometry::TVec3f& f0C, const JGeometry::TVec3f& f18, const JGeometry::TBox2f& p80, f32* out1, f32* out2, u32 c);
u8 isSamePlayerGroup(u32 i, s32 b);
u8 fn_8022D75C(u32 i);
u8 fn_8023B190(u32 i, f32* rect, u32 id);
u8 fn_8022BB48(u32 id, void* f0C);
u8 fn_8022BC38(u32 i, u32 id, void* f0C);
u8 fn_8030381C(u32 i);
void fn_803037D4(u32 i, u32 v);
void PlayMenuSound(void* mgr, u32 p, int v);
extern void* gSoundMgr;
u8 fn_80239B64(u32 i, f32* rect, u32 id, u32 p3, u32 p4, u32 p5);
u8 Player_IsEnabled(u32 i);
void fn_802397B4(void* rect, u32 id, s32 v);
float PSVECMag(void* vec);
u8 fn_8023B9CC(s32 d, f32* rect, u32 id, f32* out8, u32 e);
s32 fn_8023B8E4(f32* rect, u32 id, f32* out8);
u8 fn_8023B848(s32 d, f32* rect, u32 id, f32* out8);
s32 fn_8023B768(f32* rect, u32 id, f32* out8);
u8 fn_80233DA4(s32 r);
extern u32 lbl_80469F38[];
extern "C" f32 lbl_8046A00C[];
extern "C" f32 lbl_8053F748;
extern "C" void fn_801F8108(void* a, u32 b, u32 c, f32 d);
extern "C" void AreaManager_SetActorClearFlag(void* mgr, s32 id);
u16 getMapCellType(s32 a, s32 b);
u16 getMapTileId(s32 a, s32 b);
s32 fn_801F7A6C(void* a);
s32 fn_802DE814();
void Actor_SpawnPrizeDrops(const Actor* a);
void SpawnRupee(u32 a, void* b, u32 c);
s32 ActorPool_FindFirstOfType(void* a, u32 b);
s32 fn_801CCDA4();
s32 fn_8022F340(u32 a);
void fn_8013C830(void* a, s32 b, s32 c);
u32 IsPlayerLinked(u32 a);
s32 GetPlayerLinkTargetIndex(u32 a);
s32 fn_802357E0(u32 a);
void fn_802359A4(u32 a, s32 b);
void fn_801F6718(void* a, u32 b, u32 c, void* d, s32 e, u32 f);
void fn_80235B68(u32 a, u32 b);
extern u8 lbl_80529DEC[];                  /* +0x118/+0x11C: two table indices */
extern u8 gSaveSlots[];                  /* array of 0xC8-byte records, flags at +0x28 */
extern "C" void fn_80134DE4(void* a, s32 b, s32 c);
extern "C" void Area_GbaToTvPos(f32* a, f32* b);
extern "C" void HitPlayerGroup(u32 i, s32 b, f32* p, void* d);
extern "C" f32 lbl_8053F740;
extern "C" const f32 lbl_8053F74C;
extern "C" f32 lbl_8053F790;
extern void* gGraphicsMgr;
void Map_DrawSpriteFrame(void* a, void* b, void* c, u32 d, void* e, f32 f, f32 g);
u8 fn_80230188(s32 i);
u8 Player_IsGrabbed(s32 i);
u8 fn_8022F478(s32 i);
u8 fn_80236B50(s32 i);
u8 fn_8022D534(s32 i);
extern "C" s32 ActorPool_FindNextOfType(void* mgr, u32 code, s32 idx);
extern "C" s32 DirectionToAngle(u32 x);
extern "C" u8 lbl_8052EBC0[];
extern "C" f32 lbl_8053F73C;
extern "C" const f32 lbl_8053F7A4;
extern f32 lbl_8053F740; /* 0.0 */
extern f32 lbl_8053F744; /* 512.0 */

extern f32 lbl_8053F750; /* 3.0 */
extern f32 lbl_8053F754;
extern f32 lbl_8053F7B4;
extern f32 lbl_8053F7B8;
extern f32 lbl_8053F7BC;
extern f32 lbl_8053F7C0;
extern f32 lbl_8053F7C4;
extern f32 lbl_8053F7C8;
extern f32 lbl_8053F7CC;
u8 fn_802258D4(void* pos, u32 room);
u8 Tile_IsShallowWater(void* pos, u32 room);
void fn_801CB7A0(void* p);
s32 fn_80237060(s32 i);
extern f32 lbl_80539D44[]; /* FLT_EPSILON */
extern "C" void* Registry_GetSlotValueOrFallback(void* a, u32 b);
extern "C" u8 fn_802D7804(void* mgr, u32 id, u32 flags);
extern "C" s32 fn_802D7948(void* mgr);
extern "C" s32 fn_80456334(void* a, void* b, u32 c);
extern f32 lbl_80539D44[];
extern "C" s32 Actor_CreateByID(void* mgr, u32 name, u32 id, f32* pos, u32 arg5, s32 arg6, s32 arg7);
extern "C" u32 lbl_8053F728;
extern "C" u32 lbl_8053F72C;
extern "C" u32 lbl_80543F40;
extern "C" u32 lbl_80543F44;
extern "C" u32 lbl_80543F48;
extern "C" u32 lbl_80543F4C;
extern "C" const f32 gPrizeDropChance[];
extern "C" u32 gPrizeDropTable[];
extern "C" f32 lbl_8053F7B0;
extern "C" f32 lbl_8053F7DC;
extern "C" f32 lbl_8053F7E0;
extern "C" f32 lbl_8053F7E4;
extern "C" f64 lbl_8053F788;
extern "C" f64 lbl_8053F798;
s32 Map_GetTerrainAtPosition(void* a, int b);
u8 fn_802DEB58();
void fn_802F745C(void* a, void* b, void* c, void* d);
void PSMTXScale(void* a, f32 b, f32 c, f32 d);
void PSMTXConcat(void* a, void* b, void* c);
extern u16 lbl_8053F730[4];
extern u8 lbl_8053F738[4];
extern f32 lbl_8053F778;
extern f32 lbl_8053F77C;
extern f32 lbl_8053F780;
extern f32 lbl_8053F784;
extern f32 lbl_80469FA8[8];
extern u8 lbl_8046A020[];
extern u8 lbl_8046A034[];
void Actor_DrawSprite(Actor* a, void* p2, void* p3, const void* p4, void* p5, f32 f6, f32 f7);
s32 Actor_SyncSpriteToGba(s32 caller, s32 room, const void* pos, void* p, u8 on, s32 mode, s32 target, s32 kind, u8 b, u8 d);
void fn_80307AC8(u32 x, s32 y, void* v, void* p, s32 p6, s32 u, s32 minus1);
extern f32 lbl_8053F7A0;
}

/*
 * Actor base TU (retail 0x801EE24C-0x801F6058).
 *
 * Names that are not recoverable from call sites are left as the placeholder
 * v01..v18 / detach used by include/Game/Actor.h; the mapping to a retail
 * address is fixed by that header and by config/G4SE01/symbols.txt.
 *
 * The unit is NonMatching: the last 0x224 bytes (0x801F5E34) are the shared
 * per-TU __sinit chain owned by the ActorSinit slice and are not emitted here.
 */

/* Cross-TU helpers, still unnamed in the decomp (fn_* = retail address).  The
 * exact target symbol is irrelevant to matching because the project's objdiff
 * mask uses functionRelocDiffs=none, but the argument shape must reproduce the
 * caller's register setup. */

/* --- empty (blr) virtuals ------------------------------------------------- */

void Actor::v01() {}
void Actor::v02() {}
void Actor::v03() {}
void Actor::v06() {}
void Actor::v14() {}
void Actor::v15() {}
void Actor::v16() {}

/* --- slot 13: returns the top 5 bits of the status word (field_90) --------- */
int Actor::v13() {
    return field_90 >> 27;
}

/* --- slot 5: publishes the pending position (field_0C) as the live one ------
 * Retail copies the Vec with a paired-single load/store (xy as a pair, z as a
 * scalar); plain C++ struct assignment scalarises to 3x lfs/stfs with this
 * compiler, so the copy is written with the same inline PS asm idiom the repo
 * already uses in JMathInlineVEC. */
void Actor::v05() { JGeometry::setTVec3f(&field_0C.x, &field_18.x); }

/* --- slot 12: notify the manager of this actor's kind ---------------------- */
void Actor::v12() {
    u32 kind = v13();
    void* mgr = GetAreaManager();
    fn_802D7E04(mgr, kind);
}

/* --- slot 11: look the actor up in the manager by kind --------------------- */
u32 Actor::v11() {
    u32 result;
    if (v13() != 0) {
        result = reinterpret_cast<u32>(isRoomSwitchSet(GetAreaManager(), v13()));
    } else {
        result = 0;
    }
    return result;
}

/* --- slot 10: register this actor's kind with the manager ------------------ */
void Actor::v10(u32 a, u32 b) {
    if (v13() != 0) {
        setRoomSwitch(GetAreaManager(), v13(), b, a);
    }
}

/* --- detach (non-virtual, 0x801F3668): clear field_11C and drop from area --- */
void Actor::detach() {
    field_11C = 0;
    s32 id = field_16C;
    if (id != -1) {
        fn_802D7704(GetAreaManager(), id, field_1A8, field_04);
    } else {
        fn_802D766C(GetAreaManager(), field_1A8, field_04);
    }
}

/* --- slot 17: test point b against the actor's area/collision (0x801F15BC) -- */
int Actor::v17(int a, f32* b) {
    struct H {
        static inline int check(Actor* self, u32 r, f32* p) {
            s32 region;
            int result = 1;
            if (Tile_IsBlockedAt(p, r, 0) == 0) {
                region = self->field_198;
                u8* base = static_cast<u8*>(fn_8020D58C());
                if (fn_8020D6AC(base + 4 + base[1] * 0x784, r, p, region, 0) == 0) {
                    result = 0;
                }
            }
            return result;
        }
    };
    return H::check(this, a, b);
}

/* --- slot 18: bounds check b against the manager's world rect (0x801F165C) -- */
#pragma opt_propagation off
int Actor::v18(int a, f32* b) {
    f32 y;
    f32 x;
    int result;
    f32* rect;
    void* mgr = GetAreaManager();
    rect = (a < 8) ? reinterpret_cast<f32*>(static_cast<u8*>(mgr) + 0xcc)
                        : reinterpret_cast<f32*>(static_cast<u8*>(mgr) + 0xdc);
    result = 0;
    if ((u8)v17(a, b) != 0 || (x = b[0]) < rect[0] || (y = b[1]) < rect[1] || x >= rect[2] || y >= rect[3]) {
        result = 1;
    }
    return result;
}
#pragma opt_propagation reset
static inline void actorNormalizeCollision(JGeometry::TVec3<f32>* normal) {
    normal->normalize();
}
extern u32 lbl_80469F78[];
extern f32 lbl_8053F740;
extern u32 lbl_80469F84[];
extern u32 lbl_80469F90[];
extern u32 lbl_80469F9C[];
extern f32 lbl_8053F7A8;
extern f32 lbl_8053F7AC;

#pragma pool_data off
#pragma opt_propagation on
extern "C" u8 Actor_ResolveTerrainBox(Actor* a, RoomId id, Vec* p, void* __restrict lim, void* out2, u32 c)
{
    JGeometry::TVec3<f32> v;
    JGeometry::TVec3<f32> n;
    BOOL moved = FALSE;
    s32 i;
    struct L { static inline void corners(JGeometry::TBox2f& out, const JGeometry::TBox2f& r, f32 x, f32 y) { f32 y1, x1, y0, x0; y0 = y + r.i.y; y1 = y + r.f.y; x0 = x + r.i.x; x1 = x + r.f.x; out.i.x = x0; out.i.y = y0; out.f.x = x1; out.f.y = y1; } };
    const JGeometry::TBox2f& box = *(const JGeometry::TBox2f*)lim;
    JGeometry::TBox2f b;
    f32 dL;
    f32 dR;
    f32 dB;
    f32 dT;

    s32 cL[3] = {0, 0, 0};
    b.i.x = box.i.x;
    dL = 0.0f;
    v.x = p->x + b.i.x;
    v.y = 0.0f;
    v.z = 0.0f;
    b.i.y = box.i.y;
    f32 firstY = p->y + b.i.y;
    b.f.x = box.f.x;
    b.f.y = box.f.y;
    b.f.x -= 0.01f;
    b.f.y -= 0.01f;
    i = 0;
    for (v.y = firstY; v.y < p->y + b.f.y; v.y += 8.0f) {
        if ((u8)a->v18(id, (f32*)&v)) {
            dL = (f32)((s32)(0.125f * v.x + 1.0f) << 3) - v.x;
            cL[i != 0]++;
        }
        i++;
    }
    v.y = p->y + b.f.y;
    if ((u8)a->v18(id, (f32*)&v)) {
        dL = (f32)((s32)(0.125f * v.x + 1.0f) << 3) - v.x;
        cL[2]++;
    }

    s32 cR[3] = {0, 0, 0};
    dR = 0.0f;
    v.set(p->x + b.f.x, 0.0f, 0.0f);
    i = 0;
    for (v.y = p->y + b.i.y; v.y < p->y + b.f.y; v.y += 8.0f) {
        if ((u8)a->v18(id, (f32*)&v)) {
            dR = (p->x + box.f.x) - (f32)((s32)(0.125f * v.x) << 3);
            cR[i != 0]++;
        }
        i++;
    }
    v.y = p->y + b.f.y;
    if ((u8)a->v18(id, (f32*)&v)) {
        v.x = p->x + box.f.x;
        dR = v.x - (f32)((s32)(0.125f * v.x) << 3);
        cR[2]++;
    }

    s32 cB[3] = {0, 0, 0};
    dB = 0.0f;
    v.set(0.0f, p->y + b.i.y, 0.0f);
    i = 0;
    for (v.x = p->x + b.i.x; v.x < p->x + b.f.x; v.x += 8.0f) {
        if ((u8)a->v18(id, (f32*)&v)) {
            dB = (f32)((s32)(0.125f * v.y + 1.0f) << 3) - v.y;
            cB[i != 0]++;
        }
        i++;
    }
    v.x = p->x + b.f.x;
    if ((u8)a->v18(id, (f32*)&v)) {
        dB = (f32)((s32)(0.125f * v.y + 1.0f) << 3) - v.y;
        cB[2]++;
    }

    s32 cT[3] = {0, 0, 0};
    dT = 0.0f;
    v.set(0.0f, p->y + b.f.y, 0.0f);
    i = 0;
    for (v.x = p->x + b.i.x; v.x < p->x + b.f.x; v.x += 8.0f) {
        if ((u8)a->v18(id, (f32*)&v)) {
            dT = (p->y + box.f.y) - (f32)((s32)(0.125f * v.y) << 3);
            cT[i != 0]++;
        }
        i++;
    }
    v.x = p->x + b.f.x;
    if ((u8)a->v18(id, (f32*)&v)) {
        v.y = p->y + box.f.y;
        dT = v.y - (f32)((s32)(0.125f * v.y) << 3);
        cT[2]++;
    }

    if (out2 != NULL) {
        n.zero();
        v.x = p->x;
        v.y = p->y;
        v.z = p->z;
    }

    if ((cL[1] && !cR[1]) || (cL[0] && cL[2]) ||
        (cL[0] && !cB[2] && dL < dB && (!cR[0] || !cR[2])) ||
        (cL[2] && !cT[2] && dL < dT && (!cR[2] || !cR[0]))) {
        p->x += dL;
        moved = TRUE;
        n.x = 1.0f;
    }
    if ((cR[1] && !cL[1]) || (cR[0] && cR[2]) ||
        (cR[0] && !cB[0] && dR < dB && (!cL[0] || !cL[2])) ||
        (cR[2] && !cT[0] && dR < dT && (!cL[2] || !cL[0]))) {
        p->x -= dR;
        moved = TRUE;
        n.x = -1.0f;
    }
    if ((cB[1] && !cT[1]) || (cB[0] && cB[2]) ||
        (cB[0] && !cL[2] && dB < dL && (!cT[0] || !cT[2])) ||
        (cB[2] && !cR[2] && dB < dR && (!cT[2] || !cT[0]))) {
        p->y += dB;
        moved = TRUE;
        n.y = 1.0f;
    }
    if ((cT[1] && !cB[1]) || (cT[0] && cT[2]) ||
        (cT[0] && !cL[0] && dT < dL && (!cB[0] || !cB[2])) ||
        (cT[2] && !cR[0] && dT < dR && (!cB[2] || !cB[0]))) {
        p->y -= dT;
        moved = TRUE;
        n.y = -1.0f;
    }

    if ((u8)moved && out2 != NULL) {
        if ((u8)c) {
            JGeometry::TBox2f q;
            L::corners(q, box, v.x, v.y);
            JGeometry::TVec3<f32> acc;
            acc.x = 0.0f;
            acc.y = 0.0f;
            acc.z = 0.0f;
            if (cL[0] && (n.x > 0.0f || n.y > 0.0f)) {
                f32 q1[2];
                q1[0] = q.i.x;
                q1[1] = q.i.y;
                if ((u16)Map_GetTerrainAtPosition(q1, id) == 0xb) {
                    acc.x += 1.0f;
                    acc.y += 1.0f;
                }
            }
            if (cR[0] && (n.x < 0.0f || n.y > 0.0f)) {
                f32 q2[2];
                q2[0] = q.f.x;
                q2[1] = q.i.y;
                if ((u16)Map_GetTerrainAtPosition(q2, id) == 0xa) {
                    acc.x += -1.0f;
                    acc.y += 1.0f;
                }
            }
            if (cL[2] && (n.x > 0.0f || n.y < 0.0f)) {
                f32 q3[2];
                q3[0] = q.i.x;
                q3[1] = q.f.y;
                if ((u16)Map_GetTerrainAtPosition(q3, id) == 9) {
                    acc.x += 1.0f;
                    acc.y += -1.0f;
                }
            }
            if (cR[2] && (n.x < 0.0f || n.y < 0.0f)) {
                f32 q4[2];
                q4[0] = q.f.x;
                q4[1] = q.f.y;
                if ((u16)Map_GetTerrainAtPosition(q4, id) == 8) {
                    acc.x += -1.0f;
                    acc.y += -1.0f;
                }
            }
            if (!acc.isZero()) {
                n.set(acc);
            }
        }
        n.normalize();
        ((Vec*)out2)->x = n.x;
        ((Vec*)out2)->y = n.y;
        ((Vec*)out2)->z = n.z;
    }
    return moved;
}
#pragma pool_data reset

/* --- 0x801EE434: release a collision object back to its pool (or reactivate
 * it if it is still on-screen).  Operates on the collision object, not the
 * actor; ~Actor inlines this for field_100 and field_104.  Name is a
 * placeholder. */
extern "C" void ReleaseEmitter(void* obj) {
    if (obj != 0) {
        u8* c = static_cast<u8*>(obj);
        void* mgr = GetAreaManager();
        u8* m = static_cast<u8*>(mgr);
        bool ok = false;
        f32 span = *reinterpret_cast<f32*>(c + 0xa8) - *reinterpret_cast<f32*>(c + 0xac);
        if (*reinterpret_cast<f32*>(c + 0xa4) >= *reinterpret_cast<f32*>(m + 0xcc)) {
            if (span >= *reinterpret_cast<f32*>(m + 0xd0)) {
                if (*reinterpret_cast<f32*>(c + 0xa4) < *reinterpret_cast<f32*>(m + 0xd4)) {
                    if (span < *reinterpret_cast<f32*>(m + 0xd8)) {
                        ok = true;
                    }
                }
            }
        }
        if (ok) {
            *reinterpret_cast<u32*>(c + 0xf4) = *reinterpret_cast<u32*>(c + 0xf4) & 0xffffffbf;
            *reinterpret_cast<u32*>(c + 0xf4) = *reinterpret_cast<u32*>(c + 0xf4) | 1;
            *reinterpret_cast<u32*>(c + 0x24) = 1;
        } else {
            forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*reinterpret_cast<void**>(static_cast<u8*>(GetParticleSystem()) + 0xc), obj);
        }
    }
}

/* --- ~Actor (0x801F593C): release the two collision objects, then detach the
 * actor's model from the scene graph.  MWCC synthesises the vtable store and
 * the deleting-destructor tail; the release of field_100/field_104 is the
 * ReleaseEmitter helper inlined. */
Actor::~Actor() {
    ReleaseEmitter(field_100);
    ReleaseEmitter(field_104);
    fn_801F8448(GetActorPool(), this);
}

/* --- Actor::Actor (0x801F5AE0): default-initialise every member.  MWCC emits
 * the vtable store; the rest is field initialisation in retail order.  Field
 * names are the placeholders from Actor.h. */
static inline void initActorOrder(Actor* a, u32 i) {
    a->field_130 = -1;
    a->field_134 = -1;
    for (; (u8)i < 0x10; i++) {
        a->field_120[(u8)i] = i;
    }
}
#pragma opt_propagation on
/* Base actor constructor: puts every member in its idle state (no room, at
 * the origin, unit scale, full default health, no attacker, id 'NULL') and
 * builds the four position slots and the 0x1DC sub-object. */
Actor::Actor() {
    mRoom = 0;
    field_08 = 0;
    mPos.x = 0.0f; mPos.y = 0.0f; mPos.z = 0.0f;
    field_18.x = 0.0f; field_18.y = 0.0f; field_18.z = 0.0f;
    field_24.x = 0.0f; field_24.y = 0.0f; field_24.z = 0.0f;
    field_30.x = 0.0f; field_30.y = 0.0f; field_30.z = 0.0f;
    mVel.x = 0.0f; mVel.y = 0.0f; mVel.z = 0.0f;
    mScale.x = 1.0f; mScale.y = 1.0f; mScale.z = 1.0f;
    field_54.x = 1.0f; field_54.y = 1.0f; field_54.z = 1.0f;
    field_60 = -8.0f;
    field_64 = -8.0f;
    field_68 = 8.0f;
    field_6C = 8.0f;
    field_70.x = 0.0f; field_70.y = 0.0f; field_70.z = 0.0f;
    field_7C.x = 0.0f; field_7C.y = 0.0f; field_7C.z = 0.0f;
    field_88 = 0.0f;
    field_8C = 0.0f;
    field_90 = 0;
    field_94 = 0;
    field_98 = 0;
    field_9C = -1;
    mAttachedTo = -1;
    mStunTimer = 0;
    field_A8 = 0;
    field_AC = 0;
    mFlagsB0 = 0;
    field_B4 = 0;
    field_B8 = 0;
    field_BC = 1;
    field_C0 = 1;
    field_C4 = 0;
    field_C8 = -1;
    field_CC = 0;
    field_D0 = -1;
    field_D4 = 0;
    mHitPlayerMask = 0;
    mHitTimer = 0;
    mHitDuration = HIT_COOLDOWN;
    field_E0 = 0;
    mRapidHitTimer = 0;
    mRapidHitCount = 0;
    mHitDirection.x = 0.0f; mHitDirection.y = 0.0f; mHitDirection.z = 0.0f;
    mKnockbackMode = 0;
    mHitType = 0;
    mHitEmitterA = 0;
    mHitEmitterB = 0;
    mHealth = 4;
    mLastAttacker = -1;
    field_110 = -1;
    field_114 = 0;
    field_118 = 0;
    field_11C = 1;
    field_11D = 1;
    field_11E = 0;
    field_11F = 0;
    initActorOrder(this, 0);
    field_130 = -1;
    field_134 = 0;
    field_138 = 0;
    field_13C = 0;
    field_13D = 0;
    field_13E = 0;
    field_13F = 1;
    field_140 = 1;
    field_141 = 0;
    field_142 = 0;
    field_143 = 0;
    field_144 = 0;
    field_145 = 0;
    field_146 = 1;
    field_148 = 3;
    field_14C = 1;
    field_14D = 0;
    field_14E = 0;
    field_150 = -1;
    field_154 = 0;
    field_158 = 2;
    field_15C = 0;
    field_160 = 0;
    field_164 = 0;
    field_165 = 0;
    field_168 = 0;
    field_16C = -1;
    field_174 = 0;
    field_178 = 0;
    field_17C = 0;
    field_17D = 0;
    field_180 = 0x14;
    field_184 = 40.0f;
    mDefeatTimer = -1;
    field_18C = 0;
    mSoundSet = 0;
    field_194 = 0;
    field_195 = 0;
    field_196 = 0;
    field_198 = -1;
    field_19C = 0;
    mActorId = 'NULL';
    field_1A4 = 0;
    field_1A8 = 0;
    __construct_array(&field_1AC[0], fn_8003B2CC, 0, 0xc, 4);
    fn_801EAD68(&field_1DC);
    field_1AC[0].x = 0.0f; field_1AC[0].y = 0.0f; field_1AC[0].z = 0.0f;
    field_1AC[1].x = 0.0f; field_1AC[1].y = 0.0f; field_1AC[1].z = 0.0f;
    field_1AC[2].x = 0.0f; field_1AC[2].y = 0.0f; field_1AC[2].z = 0.0f;
    field_1AC[3].x = 0.0f; field_1AC[3].y = 0.0f; field_1AC[3].z = 0.0f;
}
/* --- 0x801EE3C0: true for the handful of actor ids that get special-cased --- */
extern "C" int fn_801EE3C0(int id) {
    if ((u16)(id - 0x68) <= 3 || (u16)(id - 0x70) <= 1 || (u16)(id - 0xaa) <= 1 ||
        (u16)id == 0x159 || (u16)(id - 0x74) <= 1 || (u16)id == 0x146 ||
        (u16)id == 0xfa || (u16)id == 0x4e) {
        return 1;
    }
    return 0;
}

/* --- 0x801EE508: register the two collision objects with the collision mgr -- */
extern "C" void fn_801EE508(Actor* a) {
    fn_801CB71C(&a->field_100, &a->field_0C, 0, -1);
    fn_801CB71C(&a->field_104, &a->field_0C, 0, 1);
}

/* --- 0x801F1184: hand the actor's id (field_19C) to a global registry ------- */
extern "C" void fn_801F1184(const Actor* a) {
    u32 id = a->field_19C;
    void* node = *reinterpret_cast<void**>(static_cast<u8*>(gGameContext) + 4);
    Registry_GetSlotValueOrFallback(*reinterpret_cast<void**>(static_cast<u8*>(node) + 8), id);
}

/* --- 0x801EE4F0: per-id float lookup table --------------------------------- */
extern "C" f32 Actor_GetEffectScale(Actor* a) {
    return lbl_8046A00C[a->field_C0];
}

/* --- 0x801F2718: forward the actor to the sound helper -------------------- */
extern "C" void fn_801F2718(const Actor* a, u32 b) {
    fn_801F8108((Actor*)a, b, a->field_198, lbl_8053F748);
}

/* --- 0x801F3780: reset the interaction state ------------------------------ */
extern "C" void fn_801F3780(Actor* a, u32 v) {
    a->field_A4 = v;
    a->field_D8 = 0;
    a->field_D5 = 0;
    a->field_E4 = 0;
    a->field_E8 = 0;
    if ((s32)a->field_108 > 0) {
        a->field_E0 = 0;
    }
}

extern "C" void fn_801CB5CC(u32 room, Vec* pos, u32 a, u32 b);
extern "C" void fn_801CB688(u32 room, Vec* pos, u32 a, u32 b);
extern u32 lbl_80469EF8[];
static inline f32 ActorRand37AC(unsigned int* base, int multiplier, const f32 one = lbl_8053F774)
{
    union { unsigned int bits; f32 value; } out;
    base[GAME_RNG_SEED / 4] = base[GAME_RNG_SEED / 4] * multiplier + 0x3C6EF35F;
    out.bits = (base[GAME_RNG_SEED / 4] >> 9) | 0x3F800000;
    return out.value - one;
}
u32 Actor_ApplyHit(Actor* actor, u32 damage, void* sourcePos, u32 effectOffset, u32 hitType, u32 playerIndex)
{
    // Apply damage and knockback once per attacker during the hit cooldown.
    s32 offsetY;
    s32 offsetZ;
    u8 handled;
    u8 blocked;
    JGeometry::TVec3<f32> impulse;

    handled = 0;
    offsetY = effectOffset;
    blocked = 1;
    offsetZ = 0;
    if (offsetY > 2) {
        offsetY = 2;
        offsetZ = 2;
    }
    if ((s32)actor->mHitTimer == 0 || ((s32)playerIndex >= 0 && !(actor->mHitPlayerMask & (1 << playerIndex)))) {
        blocked = 0;
        if ((s32)hitType == 5) {
            if (actor->mFlagsB0 & 0x01000000) {
                blocked = 1;
            } else if (actor->mFlagsB0 & 0x02000000) {
                return 1;
            }
        }
        if ((s32)hitType == 2) {
            if (actor->mFlagsB0 & 0x04000000) {
                blocked = 1;
            } else if (actor->mFlagsB0 & 0x08000000) {
                return 1;
            }
        }
    }
    if (!blocked) {
        {
            Vec* origin = (Vec*)sourcePos;
            impulse.set(actor->mPos.x - origin->x, (actor->mPos.y - actor->mPos.z) - (origin->y - origin->z), 0.0f);
            impulse.normalize();
            actor->mHitDirection.x = impulse.x;
            actor->mHitDirection.y = impulse.y;
            actor->mHitDirection.z = impulse.z;
            actor->field_A4 = 0;
        }

        if ((s32)(actor->mHitDuration - actor->mHitTimer) > Actor::RAPID_HIT_FRAMES) {
            if ((s32)hitType == 5) {
                SpawnParticleEffect(actor->mRoom, &actor->mPos, lbl_8053F774, 0x19D, offsetY, offsetZ, 0, 0, 1);
            } else if ((s32)damage > Actor::HEAVY_HIT_THRESHOLD && (s32)hitType == 1) {
                fn_801CB5CC(actor->mRoom, &actor->mPos, offsetY, offsetZ);
            } else {
                fn_801CB688(actor->mRoom, &actor->mPos, offsetY, offsetZ);
            }

            if ((s32)damage > Actor::HEAVY_HIT_THRESHOLD && ((s32)hitType == 0 || (s32)hitType == 1)) {
                f32 half;
                f32 one;
                if (lbl_8053F740 != actor->mPos.z ||
                    ((one = lbl_8053F774, half = lbl_8053F74C,
                      ActorRand37AC((unsigned int*)gGameContext, 0x19660D, one)) < half)) {
                    impulse.scale(lbl_8053F7B0);
                    actor->mKnockbackMode = 1;
                } else {
                    actor->mKnockbackMode = 2;
                    f32 scale = lbl_8053F7A4;
                    f32 lift = ActorRand37AC((unsigned int*)gGameContext, 0x19660D, one);
                    impulse.z += half + lift;
                    impulse.scale(scale);
                }
            } else {
                impulse.scale(lbl_8053F7B0);
                actor->mKnockbackMode = 0;
            }
            if ((s32)actor->mHitType != 6) {
                ((JGeometry::TVec3<f32>*)&actor->mVel)->add(impulse);
            }
        } else {
            if ((s32)actor->mRapidHitCount == 0) {
                actor->mRapidHitTimer = Actor::RAPID_HIT_FRAMES;
            }
            actor->mRapidHitCount = actor->mRapidHitCount + 1;
        }
        if ((s32)playerIndex >= 0) {
            actor->mHitPlayerMask |= (1 << playerIndex);
        }
        actor->mHitType = hitType;
        if ((s32)actor->mHitType == 5) {
            s32 actorId = actor->mActorId;
            switch (actorId) {
            case 'TZOK':
            case 'SLK2': break;
            default:
                if (actorId == 'TINK' || (s32)(actor->mHealth - damage) <= 0) {
                    if (actor->mHitEmitterA != 0) {
                        void* manager = GetParticleSystem();
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)manager + 0xC), actor->mHitEmitterA);
                        actor->mHitEmitterA = 0;
                    }
                    if (actor->mHitEmitterB != 0) {
                        void* manager = GetParticleSystem();
                        forceDeleteEmitter__17JPAEmitterManagerFP14JPABaseEmitter(*(void**)((u8*)manager + 0xC), actor->mHitEmitterB);
                        actor->mHitEmitterB = 0;
                    }
                    f32 effectScale = lbl_8046A00C[actor->field_C0];
                    actor->mHitEmitterA = (void*)SpawnParticleEffect(actor->mRoom, &actor->mPos, effectScale, 0xBB, 0, -1, 0, 0, 1);
                    actor->mHitEmitterB = (void*)SpawnParticleEffect(actor->mRoom, &actor->mPos, effectScale, 0xBC, 0, 1, 0, 0, 1);
                } else {
                    fn_801CB5CC(actor->mRoom, &actor->mPos, offsetY, offsetZ);
                }
            }
        }
        if ((s32)actor->mHitType == 6) {
            actor->field_E0 = 1;
        } else {
            actor->mHitTimer = Actor::HIT_COOLDOWN;
            actor->mHitDuration = Actor::HIT_COOLDOWN;
        }
        if ((s32)damage > 0) {
            actor->mLastAttacker = playerIndex;
        }
        actor->mHealth = actor->mHealth - damage;
        if ((s32)actor->mHealth <= 0) {
            actor->mHealth = 0;
            if ((s32)actor->mSoundSet > 0) {
                Actor_PlaySound(actor, lbl_80469F38[actor->mSoundSet - 1], 0);
            }
            if ((s32)actor->mRapidHitCount == 0) Actor_PlaySound(actor, 0x40002, 0);
        } else {
            if ((s32)actor->mSoundSet > 0) {
                Actor_PlaySound(actor, lbl_80469EF8[actor->mSoundSet - 1], 0);
            }
            if ((s32)actor->mRapidHitCount == 0) Actor_PlaySound(actor, 0x40002, 0);
        }
        handled = 1;
    }
    return handled;
}

inline void ActorMotionTrail(Actor* a, const JGeometry::TVec3<f32>& old,
    const JGeometry::TVec3<f32>& direction, JGeometry::TVec3<f32>& pos,
    f32 distance, f32 scale, u32 id) {
    for(f32 t=0.0f;t<distance;t+=4.0f) {
        pos=direction;
        pos.scale(t);
        pos.add(old);
        u8* e=(u8*)SpawnParticleEffect(a->field_04,&pos,1.0f,id,0,0,0,0,1);
        if(e) {
            *(s32*)(e+0x24)=1;
            *(f32*)(e+0x28)=2.0f;
            *(f32*)(e+0xb0)=scale;
            *(f32*)(e+0xb4)=scale;
        }
    }
}

inline s32 ActorClampTimer(s32 value) { return value <= 0 ? 0 : value; }
extern "C" s32 fn_801F3D94(Actor* a, u8 flag) {
	typedef JGeometry::TVec3<f32> V3;
	u32 id;
    V3 old, randomPos, effectPos, d;
    V3* trailPos;
    f32 t, s, dist;
    s32 result = 0;
	if ((s32)a->field_D8 != 0) {
		u8 removed = 0;
		if (flag && a->field_C4 == 0) {
			old = *(V3*)&a->field_0C;
			switch (a->field_F8) {
			case 0:
				a->field_D8--;
				((V3*)&a->field_3C)->scale(.78f);
				((V3*)&a->field_0C)->add(*(V3*)&a->field_3C);
				break;
			case 1:
				a->field_D8--;
				((V3*)&a->field_3C)->scale(.88f);
				((V3*)&a->field_0C)->add(*(V3*)&a->field_3C);
				break;
			case 2:
				if (a->field_0C.z > 0.0f) {
					a->field_3C.z += -1.0f;
					((V3*)&a->field_3C)->scale(.96f);
				} else {
					a->field_D8--;
				}
				((V3*)&a->field_0C)->add(*(V3*)&a->field_3C);
				if (a->field_0C.z <= 0.0f) {
					a->field_0C.z = 0.0f;
					if (a->field_3C.z < -2.0f) {
						a->field_3C.z *= -.6f;
						a->field_3C.x *= .8f;
						a->field_3C.y *= .8f;
						SpawnParticleEffect(a->field_04, &a->field_0C, 1.0f, 0x3cf, 0, 0, 0, 0, 1);
					} else {
						a->field_3C.x = a->field_3C.y = a->field_3C.z = 0.0f;
					}
				}
				if ((s32)a->field_D8 == 0) {
					a->field_3C.x = a->field_3C.y = a->field_3C.z = 0.0f;
					a->field_0C.z = 0.0f;
				}
				break;
			}
			if (0.0f == a->field_0C.z && ((V3*)&a->field_3C)->squared() > 1.0f) {
				f32 ratio = 0.9f;
                if (a->field_1A0 == 0x534c4b32) {
					t = 1.0f;
				} else {
					t = lbl_8046A00C[a->field_C0];
				}
				s = ratio * t;
				if (s > 0.0f) {
					d.sub(*(V3*)&a->field_0C, old);
					dist = d.normalize();
					if (fn_802258D4(&a->field_0C, a->field_04) || Tile_IsShallowWater(&a->field_0C, a->field_04)) {
						id = 0x3d4;
					} else {
						id = 0x3d3;
					}
                    trailPos = &effectPos;
                    ActorMotionTrail(a,old,d,*trailPos,dist,s,id);
				}
			}
		} else {
			a->field_D8--;
		}
		if ((s32)a->field_108 <= 0 && (s32)a->field_E0 == 0 &&
			(s32)a->field_D8 <= ActorClampTimer((s32)a->field_DC - 8)) {
			if ((s32)a->field_FC == 0) {
				a->field_E0 = 1;
			} else {
				a->field_E0 = 0x1e;
			}
			a->field_D8 = 0;
			removed = 1;
			a->field_3C.x = a->field_3C.y = a->field_3C.z = 0.0f;
			if (a->field_100 != 0) {
				s32 idx = a->field_10C;
				s32 n = 0xf;
				if (idx >= 0 && idx < 4) {
					n = idx;
				}
				Actor_CreateByID(GetActorPool(), 0x424c5a45, a->field_04, (f32*)&a->field_0C, n, -1, idx);
			}
		} else if ((s32)a->field_D8 == 0) {
			removed = 1;
		}
		if (removed) {
			fn_801CB7A0(a->field_100);
			fn_801CB7A0(a->field_104);
		}
		result = 1;
	} else if ((s32)a->field_E0 != 0) {
		if ((s32)a->field_E0 == 0x1e) {
			f32 sc = lbl_8046A00C[a->field_C0];
			u32 effect = 0xffff;
			switch (a->field_FC) {
			case 1:
			case 2:
				if (a->field_10C >= 0 && a->field_10C < 4 && fn_80237060(a->field_10C) >= 2) {
					SpawnParticleEffect(a->field_04, &a->field_0C, sc, 0x17a, 1, 1, 0, 0, 1);
					SpawnParticleEffect(a->field_04, &a->field_0C, sc, 0x17b, 1, 1, 0, 0, 1);
					Actor_PlaySound(a, 0x5006b, 0);
					goto done;
				}
				effect = 0x174;
				break;
			case 5:
				effect = 0x179;
				break;
			case 4:
				effect = 0x17c;
				break;
			case 3:
				f32 x;
                f32 y = a->field_EC.y;
                x = a->field_EC.x;
                f64 ay = __fabs(y);
                f64 ax = __fabs(x);
                if (ax > ay) {
					if (x < 0.0f) {
						effect = 0x176;
					} else {
						effect = 0x177;
					}
				} else if (y < 0.0f) {
					effect = 0x178;
				} else {
					effect = 0x175;
				}
				break;

			}
			if ((u16)effect != 0xffff) {
				SpawnParticleEffect(a->field_04, &a->field_0C, sc, effect, 1, 1, 0, 0, 1);
			}
		}
	done:
		a->field_E0--;
		a->field_3C.x = a->field_3C.y = a->field_3C.z = 0.0f;
		if ((s32)a->field_E0 == 0) {
			a->v07();
		}
		result = 1;
	} else {
		a->field_D5 = 0;
	}
	if ((s32)a->field_E8 > 0) {
		if ((s32)a->field_E4 > 0) {
			a->field_E4--;
		} else {
            randomPos.set(
                8.0f*(2.0f*ActorRand37AC((unsigned int*)gGameContext,0x19660d,1.0f)-1.0f)+a->field_0C.x,
                8.0f*(2.0f*ActorRand37AC((unsigned int*)gGameContext,0x19660d,1.0f)-1.0f)+a->field_0C.y,
                a->field_0C.z);
			if ((s32)a->field_FC == 5) {
				SpawnParticleEffect(a->field_04, &randomPos, 1.0f, 0x19d, 0, 2, 0, 0, 1);
			} else {
				SpawnParticleEffect(a->field_04, &randomPos, 1.0f, 0x24a, 0, 2, 0, 0, 1);
				SpawnParticleEffect(a->field_04, &randomPos, 1.0f, 0x24b, 0, 2, 0, 0, 1);
			}
			Actor_PlaySound(a, 0x40002, 0);
			a->field_E8--;
			if ((s32)a->field_E8 > 0) {
				a->field_E4 = 5;
			}
		}
	}
	if (result != 0 && (s32)a->field_108 <= 0) {
		result = -1;
	}
	return result;
}

/* --- 0x801F36D4: claim the interaction slot -------------------------------- */
extern "C" u8 fn_801F36D4(Actor* a, s32 v) {
    u32 claimed = 0;
    if (a->field_CC == 0 && a->field_C4 == 0) {
        a->field_CC = 1;
        a->field_D0 = v;
        claimed = 1;
    }
    return claimed;
}

/* --- 0x801F34DC: detach the actor's area slot ----------------------------- */
extern "C" void Actor_SetClearFlag(Actor* a) {
    s32 id = a->field_16C;
    if (id != -1) {
        AreaManager_SetActorClearFlag(GetAreaManager(), id);
    }
}

/* --- 0x801F3708: consume the pending position (field_3C) ------------------ */
extern "C" u8 fn_801F3708(Actor* a, const f32* p) {
    u32 done = 0;
    if (a->field_C4 != 0) {
        a->field_C4 = 0;
        done = 1;
        a->field_3C = *(const Vec*)p;
    }
    return done;
}

/* --- 0x801F3744: open the interaction slot -------------------------------- */
extern "C" u8 fn_801F3744(Actor* a, s32 v) {
    u32 opened = 0;
    if (a->field_C4 == 0) {
        a->field_C4 = 1;
        a->field_C8 = v;
        a->field_CC = 0;
        a->field_D0 = -1;
        a->field_110 = v;
        opened = 1;
    }
    return opened;
}

/* --- 0x801F349C: publish a position into field_30 (paired-single copy) ---- */
extern "C" void fn_801F349C(Actor* a, u32 x, f32* p) {
    if (a->field_17C != 0) return;
    if ((s32)a->field_174 > 0) return;
    JGeometry::setTVec3f(p, &a->field_30.x);
    a->field_178 = x;
    a->field_17C = 1;
    a->field_174 = 0;
}

/* --- 0x801F3518: clear field_11C and detach the area slot ----------------- */
extern "C" void fn_801F3518(Actor* a) {
    a->field_11C = 0;
    s32 id = a->field_16C;
    if (id != -1) {
        AreaManager_SetActorClearFlag(GetAreaManager(), id);
    }
}

/* --- 0x801F317C: write four derived coordinates --------------------------- */
extern "C" void fn_801F317C(const Actor* a, f32* out) {
    ((JGeometry::TBox2<f32>*)out)->set(
        a->field_70.x + a->field_0C.x,
        a->field_70.y + a->field_0C.y - a->field_0C.z,
        a->field_70.z + a->field_0C.x,
        a->field_7C.x + a->field_0C.y - a->field_0C.z);
}

/* --- 0x801F355C: release the actor's area slot (does not clear field_11C) --- */
extern "C" void fn_801F355C(Actor* a) {
    s32 id = a->field_16C;
    if (id != -1) {
        fn_802D7704(GetAreaManager(), id, 0, a->field_04);
    }
}

/* --- 0x801F35AC: clear field_11C, then release the area slot --------------- */
extern "C" void Actor_Deactivate(Actor* a) {
    a->field_11C = 0;
    s32 id = a->field_16C;
    if (id != -1) {
        fn_802D7704(GetAreaManager(), id, 0, a->field_04);
    }
}

/* --- 0x801F329C: actor-kind match test ------------------------------------- */
extern "C" u32 Actor_NeedsGbaToTvPos(Actor* a, u32 x) {
    u32 r = 0;
    if (GetPlayerRoom(x) < 8) {
        if ((s32)a->field_04 == 8) {
            r = 1;
        }
    }
    return r;
}

/* --- 0x801F26CC: forward the actor to the model helper with field_198 ------ */
extern "C" void fn_801F26CC(Actor* a, u32 b) {
    fn_801F7F58(GetActorPool(), a, b, a->field_198, lbl_8053F748);
}

/* --- 0x801F3128: midpoint of the two derived edge points ------------------- */
extern "C" void Actor_GetHitBox(const Actor* a, f32* out);
extern "C" void Actor_GetHitBoxCenter(Actor* a, f32* out) {
    JGeometry::TBox2<f32> box;
    box.set(a->field_60 + a->field_0C.x,
            a->field_64 + a->field_0C.y - a->field_0C.z,
            a->field_68 + a->field_0C.x,
            a->field_6C + a->field_0C.y - a->field_0C.z);
    ((JGeometry::TVec2<f32>*)out)->set(0.5f * (box.i.x - box.f.x) + box.f.x,
                                   0.5f * (box.i.y - box.f.y) + box.f.y);
}

/* --- 0x801F31C4: four derived coordinates (field_60 band) ------------------ */
extern "C" void Actor_GetHitBox(const Actor* a, f32* out) {
    ((JGeometry::TBox2<f32>*)out)->set(
        a->field_60 + a->field_0C.x,
        a->field_64 + a->field_0C.y - a->field_0C.z,
        a->field_68 + a->field_0C.x,
        a->field_6C + a->field_0C.y - a->field_0C.z);
}

/* --- 0x801F2DB4: submit/refresh a record code against the actor ------------ */
extern "C" u32 fn_801F2DB4(Actor* a, u32 b, u32 c, void* buf) {
    u32 ok = 0;
    s32 i = fn_801F82CC(GetActorPool(), a, a->field_195, lbl_8053F748);
    if (i >= 0 && i != a->field_198) {
        Actor* p = ActorPool_GetByHandle(GetActorPool(), i);
        u8 sel = 0;
        if ((b == 0x4E554C4C || b == p->field_1A0)
            && (c == 0x4E554C4C || c != p->field_1A0)) {
            sel = 1;
            if (buf != 0) {
                u32* q = (u32*)buf;
                while (*q != 0x4E554C4C) {
                    if (*q == p->field_1A0) {
                        sel = 0;
                        break;
                    }
                    q++;
                }
            }
        }
        if (sel != 0) {
            JGeometry::TVec3<f32> v(*(JGeometry::TVec3<f32>*)&a->field_0C);
            v -= *(JGeometry::TVec3<f32>*)&p->field_3C;
            ok = Actor_ApplyHit(a, p->field_118, (Vec*)&v, 0, p->field_168, p->field_110);
        } else {
            if (c != 0x48424D42) {
                ok = 1;
                switch (p->field_1A0) {
                case 0x5357424D:
                    fn_801CB538(a->field_04, &p->field_0C, 0, 0);
                    break;
                case 0x46495245:
                    if (fn_801EAC54(&a->field_1DC, p->field_198) != 0) {
                        fn_801CB538(a->field_04, &p->field_0C, 0, 0);
                        SpawnParticleEffect(a->field_04, &p->field_0C, lbl_8053F774, 0x19D, 0, 0, 0, 0, 1);
                    }
                    break;
                }
            } else {
                ok = 0;
            }
        }
        if ((u8)ok != 0) {
            p->field_164 = 1;
        }
    }
    return (u8)ok;
}

/* --- 0x801F2B20: set field_168, notify the model mgr, consume field_164 ---- */
extern "C" u8 fn_801F2B20(Actor* a, u32 v) {
    u8 prev = a->field_164;
    a->field_168 = v;
    fn_801F84C4(GetActorPool(), a);
    if (a->field_164 != 0) {
        a->field_164 = 0;
    }
    return prev;
}

/* --- 0x801EF510: build a default record (copied from a global) and submit --- */
extern "C" void fn_801EF510(Actor* a) {
    UnkBlob44 local = lbl_80469FC8;
    fn_801F2DB4(a, 0x4E554C4C, 0x4E554C4C, &local);
}

extern "C" void Actor_DrawSpriteShadow(void* resourceKey, void* frame, f32* position, const void* drawSettings) {
    // Draw the sprite in black at half the original alpha.
    UnkDrawRec shadow;
    *(u32*)&shadow.field_10 = -1;
    *(u32*)&shadow.field_14 = -1;
    for (u8 i = 0; i < 16; i++) {
        shadow.field_00[i] = i;
    }
    *(u32*)&shadow.field_10 = -1; *(u32*)&shadow.field_14 = 0;
    shadow.field_18 = 0;
    shadow.field_1C = 0;
    shadow.field_1D = 0;
    shadow.field_1E = 0;
    shadow.field_1F = 1;
    shadow.field_20 = 1;
    shadow.field_21 = 0;
    shadow.field_22 = 0;
    shadow.field_23 = 0;
    shadow.field_24 = 0;
    shadow.field_25 = 0;
    shadow.field_26 = 1;
    shadow.field_28 = 3;
    shadow.field_2C = 1;
    shadow.field_2D = 0;
    shadow.field_2E = 0;
    shadow.field_30 = -1;
    shadow.field_34 = 0;
    shadow.field_38 = 2;
    
    if (drawSettings) {
        shadow = *(const UnkDrawRec*)drawSettings;
    }

    shadow.field_10 = 0;
    shadow.field_11 = 0;
    shadow.field_12 = 0;
    shadow.field_13 >>= 1;
    shadow.field_28 = 1;
    shadow.field_2E = 0x3f;
    shadow.field_1C = 0;
    *(s8*)&shadow.field_1D = -2;
    shadow.field_20 = 0;
    void* resources = *(void**)((u8*)gGameContext + GAME_UI_ARCHIVE);
    void* sprite = (void*)((EffResMgr*)resources)->load('SOB ', resourceKey);
    Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), position, sprite, (u32)frame, &shadow, lbl_8053F774, lbl_8053F774);
}

/* --- 0x801F3604: detach from the area manager (no field_11C clear) ---------- */
extern "C" void Actor_DetachFromArea(Actor* a) {
    s32 id = a->field_16C;
    if (id != -1) {
        fn_802D7704(GetAreaManager(), id, a->field_1A8, a->field_04);
    } else {
        fn_802D766C(GetAreaManager(), a->field_1A8, a->field_04);
    }
}

/* --- 0x801F4694: replay the recorded state + default code ------------------- */
extern "C" void Actor_PlayDefeatSounds(const Actor* a) {
    if ((s32)a->field_190 > 0) {
        Actor_PlaySound((Actor*)a, lbl_80469F38[a->field_190 - 1], 0);
    }
    if ((s32)a->field_E8 == 0) {
        Actor_PlaySound((Actor*)a, 0x40002, 0);
    }
}

/* --- 0x801F320C: kind test against field_04 -------------------------------- */
extern "C" u32 Actor_IsPlayerInRoom(const Actor* a, u32 x) {
    s32 id = a->field_04;
    u32 r = 0;
    s32 k = GetPlayerRoom(x);
    if (k == id) {
        goto hit;
    }
    u8 ok = 0;
    if (GetPlayerRoom(x) < 8) {
        if ((s32)a->field_04 == 8) {
            ok = 1;
        }
    }
    if (ok != 0) {
hit:
        r = 1;
    }
    return r;
}

/* --- 0x801F2FAC: run the 4-slot collision sweep, returning whether any hit -- */
extern "C" u8 fn_801F2FAC(Actor* a) {
    void* p;
    u32 acc = 0;
    u32 i;
    for (i = 0; (s32)i < 4; i++) {
        u32 buf[2];
        if ((s32)i == (s32)Actor_FindOverlappingPlayer(a, 0, buf, 1, i)) {
            acc = (acc | Actor_ApplyHit(a, fn_8023B6CC(i), GetPlayerPosition(i), 0, buf[0], i)) & 0xff;
        }
    }
    return acc;
}

/* --- 0x801F305C: same sweep, but emit the default record when nothing hit --- */
#pragma optimization_level 3
extern "C" u32 fn_801F305C(Actor* a) {
    u8 hit = fn_801F2FAC(a);
    if (hit == 0) {
        return fn_801F2DB4(a, 0x4E554C4C, 0x4E554C4C, 0);
    }
    return hit;
}
#pragma optimization_level reset
/* --- 0x801F32F4: fill the four field_1AC bounds from the collision slots ---- */
extern "C" void fn_801F32F4(Actor* a) {
    u8 ok = 0;
    Actor* p = a;
    u32 i;
    for (i = 0; (s32)i < 4; i++) {
        ok = 0;
        if (GetPlayerRoom(i) < 8) {
            if ((s32)a->field_04 == 8) {
                ok = 1;
            }
        }
        if (ok != 0) {
            f32 v[3];
            Area_TvToGbaPos(GetPlayerPosition(i), v);
            p->field_1AC[0].x = v[0];
            p->field_1AC[0].y = v[1];
            p->field_1AC[0].z = v[2];
        } else {
            f32* q = (f32*)GetPlayerPosition(i);
            p->field_1AC[0].x = q[0];
            p->field_1AC[0].y = q[1];
            p->field_1AC[0].z = q[2];
        }
        p = (Actor*)((u8*)p + 0xc);
    }
}

/* --- 0x801F2618: recompute field_0C through the model helper ---------------- */
extern "C" u8 Actor_ResolveTerrainCollision(Actor* a, f32* out, u32 c) {
    u32 r = 0;
    if ((s32)a->field_174 <= 0) {
        f32 v1[3];
        f32 v0[3];
        if (Actor_SweepTerrainCollision(a, a->field_04, *(const JGeometry::TVec3f*)&a->field_0C, *(const JGeometry::TVec3f*)&a->field_18,
                        *(const JGeometry::TBox2f*)((u8*)a + 0x80), v1, v0, c)) {
            a->field_0C.x = v1[0];
            a->field_0C.y = v1[1];
            a->field_0C.z = v1[2];
            if (out != 0) {
                out[0] = v0[0];
                out[1] = v0[1];
                out[2] = v0[2];
            }
            r = 1;
        }
    }
    return (u8)r;
}

/* --- 0x801F2740: per-slot overlap test, returns a 4-bit slot mask ----------- */
extern "C" u8 Actor_GetOverlappingPlayerMask(const Actor* a, s32 b) {
    JGeometry::TBox2<f32> rect;
    rect.set(a->field_60 + a->field_0C.x,
             a->field_64 + a->field_0C.y - a->field_0C.z,
             a->field_68 + a->field_0C.x,
             a->field_6C + a->field_0C.y - a->field_0C.z);
    u32 id;
    u32 acc = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (i == b) {
            continue;
        }
        id = a->field_04;
        u8* mgr = (u8*)GetAreaManager();
        if (mgr[id + 0x131df] == 0) {
            if (__fabs(a->field_0C.z - ((f32*)GetPlayerPosition(i))[2]) > lbl_8053F748) {
                continue;
            }
        }
        if (isSamePlayerGroup(i, b) != 0) {
            continue;
        }
        if (fn_8022D75C(i) != 0) {
            continue;
        }
        if (fn_8023B190(i, (f32*)&rect, a->field_04) == 0) {
            continue;
        }
        acc = (acc | (1 << i)) & 0xff;
    }
    return (u8)acc;
}

/* --- 0x801F0D20: toggle the four sound slots for the given action ----------- */
extern "C" void Actor_PlayJingle(Actor* a, u32 p) {
    if (p == 3 || p == 0x42) {
        if ((s32)a->field_04 >= 8) {
            if (fn_8022BB48(a->field_04, &a->field_0C) == 0) {
                return;
            }
        }
        u8 found = 0;
        for (s32 i = 0; i < 4; i++) {
            if ((((u8*)gGameContext)[0x82] & (u8)(1 << i)) == 0) {
                continue;
            }
            if ((s32)a->field_04 < 8) {
                continue;
            }
            if (fn_8022BC38(i, a->field_04, &a->field_0C) == 0) {
                continue;
            }
            if (fn_8030381C(i) == 0) {
                continue;
            }
            if (p == 3) {
                fn_803037D4(i, 0xf);
            } else {
                fn_803037D4(i, 0xe);
            }
            found = 1;
        }
        if (found == 1) {
            return;
        }
    }
    PlayMenuSound(gSoundMgr, p, -1);
}

/* --- 0x801F2A10: does any slot overlap the actor's bounds rect? ------------- */
extern "C" u32 fn_801F2A10(Actor* a, s32 b, u32 p3, u32 p4, u32 p5) {
    u32 id;
    s32 i;
    JGeometry::TBox2<f32> bounds;
    bounds.set(
        a->field_60 + a->field_0C.x,
        a->field_64 + a->field_0C.y - a->field_0C.z,
        a->field_68 + a->field_0C.x,
        a->field_6C + a->field_0C.y - a->field_0C.z);
    for (i = 0; i < 4; i++) {
        u8* buf;
        id = a->field_04;
        buf = (u8*)GetAreaManager();
        if (buf[id + 0x131df] == 0) {
            volatile f32* p = (f32*)GetPlayerPosition(i);
            f32 z = p[2];
            if (__fabs(a->field_0C.z - z) > lbl_8053F748) {
                continue;
            }
        }
        if (isSamePlayerGroup(i, b) != 0) {
            continue;
        }
        if (fn_80239B64(i, (f32*)&bounds, a->field_04, p3, p4, p5) == 0) {
            continue;
        }
        return 1;
    }
    return 0;
}

static inline bool v04Overlap(const JGeometry::TBox2<f32>& rect, const f32* p) {
    JGeometry::TBox2<f32> box = rect;
    JGeometry::TBox2<f32> other(-12.0f + p[0], -28.0f + p[1] - p[2], 12.0f + p[0], 12.0f + p[1] - p[2]);
    return box.intersect(other);
}

typedef JGeometry::TBox2<f32> V04Box;
typedef JGeometry::TVec2<f32> V04Vec;
static inline bool v04BoxesOverlap(const V04Box& a, const V04Box& b) {
    V04Box box(a);
    return box.intersect(b);
}
static inline bool v04A(const V04Box& rect, const f32* p) {
    V04Box box(rect);
    V04Box other(-12.0f, -28.0f, 12.0f, 12.0f);
    other.addPos(p[0], p[1]);
    other.i.y -= p[2];
    other.f.y -= p[2];
    return box.intersect(other);
}
static inline bool v04B(const V04Box& rect, const f32* p) {
    V04Box other(-12.0f, -28.0f, 12.0f, 12.0f);
    other.addPos(p[0], p[1]);
    other.addPos(0.0f, -p[2]);
    return v04BoxesOverlap(rect, other);
}
static inline bool v04C(const V04Box& rect, const f32* p) {
    return v04BoxesOverlap(rect, V04Box(-12.0f + p[0], -28.0f + p[1] - p[2], 12.0f + p[0], 12.0f + p[1] - p[2]));
}
static inline void v04PlayerBox(V04Box& out, const f32* p) {
    out.set(-12.0f + p[0], -28.0f + p[1] - p[2], 12.0f + p[0], 12.0f + p[1] - p[2]);
}
static inline bool v04D(const V04Box& rect, const f32* p) {
    V04Box other;
    v04PlayerBox(other, p);
    return v04BoxesOverlap(rect, other);
}
static inline bool v04E(const V04Box& rect, const f32* p) {
    V04Vec lo(-12.0f + p[0], -28.0f + p[1] - p[2]);
    V04Vec hi(12.0f + p[0], 12.0f + p[1] - p[2]);
    V04Box box(rect);
    box.i.setMax(lo);
    box.f.setMin(hi);
    return box.isValid();
}
static inline bool v04F(const V04Box& rect, const f32* p) {
    V04Vec i(rect.i);
    i.setMax(V04Vec(-12.0f + p[0], -28.0f + p[1] - p[2]));
    V04Vec f(rect.f);
    f.setMin(V04Vec(12.0f + p[0], 12.0f + p[1] - p[2]));
    return f.isAbove(i);
}
static inline bool v04G(const V04Box& rect, const f32* p) {
    V04Box other(V04Vec(-12.0f + p[0], -28.0f + p[1] - p[2]), V04Vec(12.0f + p[0], 12.0f + p[1] - p[2]));
    V04Box box(rect);
    return box.intersect(other);
}
static inline bool v04H(const V04Box& rect, const f32* p) {
    f32 x0 = rect.i.x;
    f32 y0 = rect.i.y;
    f32 x1 = rect.f.x;
    f32 y1 = rect.f.y;
    V04Box other(-12.0f + p[0], -28.0f + p[1] - p[2], 12.0f + p[0], 12.0f + p[1] - p[2]);
    if (x0 <= other.i.x) x0 = other.i.x;
    if (y0 <= other.i.y) y0 = other.i.y;
    if (x1 >= other.f.x) x1 = other.f.x;
    if (y1 >= other.f.y) y1 = other.f.y;
    return x1 >= x0 && y1 >= y0 ? true : false;
}

static inline bool v04I(const V04Box& rect, const f32* p) {
    f32 z = p[2];
    V04Box box(rect);
    V04Box other(-12.0f + p[0], -28.0f + p[1] - z, 12.0f + p[0], 12.0f + p[1] - z);
    return box.intersect(other);
}
static inline bool v04J(const V04Box& rect, const f32* p) {
    V04Box box(rect);
    const f32& z = p[2];
    V04Box other(-12.0f + p[0], -28.0f + p[1] - z, 12.0f + p[0], 12.0f + p[1] - z);
    return box.intersect(other);
}
static inline bool v04K(const V04Box& rect, const f32* p, const f32 z) {
    V04Box box(rect);
    V04Box other(-12.0f + p[0], -28.0f + p[1] - z, 12.0f + p[0], 12.0f + p[1] - z);
    return box.intersect(other);
}
static inline bool v04L(const V04Box& rect, const f32* p) {
    V04Box box;
    box.i = rect.i;
    box.f.x = rect.f.x;
    box.f.y = rect.f.y;
    V04Box other(-12.0f + p[0], -28.0f + p[1] - p[2], 12.0f + p[0], 12.0f + p[1] - p[2]);
    return box.intersect(other);
}
static inline bool v04M(const V04Box& rect, const f32* p) {
    V04Box box;
    box.i = rect.i;
    V04Box other(-12.0f + p[0], -28.0f + p[1] - p[2], 12.0f + p[0], 12.0f + p[1] - p[2]);
    box.f.x = rect.f.x;
    box.f.y = rect.f.y;
    return box.intersect(other);
}
static inline bool v04N(const V04Box& rect, const f32* p) {
    V04Vec i(rect.i);
    V04Box other(-12.0f + p[0], -28.0f + p[1] - p[2], 12.0f + p[0], 12.0f + p[1] - p[2]);
    V04Vec f(rect.f);
    i.setMax(other.i);
    f.setMin(other.f);
    return f.isAbove(i);
}
static inline bool v04O(const V04Box& rect, const f32* p) {
    V04Box other(-12.0f + p[0], -28.0f + p[1] - p[2], 12.0f + p[0], 12.0f + p[1] - p[2]);
    V04Vec f(rect.f);
    V04Vec i(rect.i);
    i.setMax(other.i);
    f.setMin(other.f);
    return f.isAbove(i);
}

static inline bool v04P(const V04Box& rect, const f32* p) {
    V04Box box(rect);
    f32 z = p[2];
    V04Box other(-12.0f + p[0], -28.0f + p[1] - z, 12.0f + p[0], 12.0f + p[1] - z);
    return box.intersect(other);
}
static inline bool v04Q(const V04Box& rect, const f32* p) {
    V04Box box(rect);
    V04Box other;
    f32 z = p[2];
    other.set(-12.0f + p[0], -28.0f + p[1] - z, 12.0f + p[0], 12.0f + p[1] - z);
    return box.intersect(other);
}
static inline bool v04R(const V04Box& rect, const f32* p) {
    V04Box other;
    V04Vec i(rect.i);
    f32 z = p[2];
    V04Vec f(rect.f);
    other.set(-12.0f + p[0], -28.0f + p[1] - z, 12.0f + p[0], 12.0f + p[1] - z);
    i.setMax(other.i);
    f.setMin(other.f);
    return f.isAbove(i);
}
static inline bool v04S(const V04Box& rect, const f32* p) {
    V04Box box(rect);
    V04Box other;
    JGeometry::TVec3<f32> pos;
    pos.x = p[0];
    pos.y = p[1];
    pos.z = p[2];
    other.set(-12.0f + pos.x, -28.0f + pos.y - pos.z, 12.0f + pos.x, 12.0f + pos.y - pos.z);
    return box.intersect(other);
}
static inline void v04SetBox(V04Box& out, const f32 x, const f32 y, const f32 z) {
    out.set(-12.0f + x, -28.0f + y - z, 12.0f + x, 12.0f + y - z);
}
static inline bool v04T(const V04Box& rect, const f32* p) {
    V04Box box(rect);
    V04Box other;
    v04SetBox(other, p[0], p[1], p[2]);
    return box.intersect(other);
}
static inline bool v04U(const V04Box& rect, const f32* p) {
    V04Box other;
    v04SetBox(other, p[0], p[1], p[2]);
    V04Box box(rect);
    return box.intersect(other);
}
static inline void v04SetBoxZ(V04Box& out, const f32* p, f32 z) {
    out.set(-12.0f + p[0], -28.0f + p[1] - z, 12.0f + p[0], 12.0f + p[1] - z);
}
static inline bool v04V(const V04Box& rect, const f32* p) {
    V04Box other;
    v04SetBoxZ(other, p, p[2]);
    return v04BoxesOverlap(rect, other);
}

/* --- v04 (0x801F5790): per-slot ground/overlap prologue --------------------- */
void Actor::v04() {
    if (field_0C.z <= 16.0f && field_68 - field_60 > 0.0f && field_6C - field_64 > 0.0f) {
        JGeometry::TBox2<f32> rect;
        rect.set(field_60 + field_0C.x, field_64 + field_0C.y - field_0C.z,
                 field_68 + field_0C.x, field_6C + field_0C.y - field_0C.z);
        s32 id;
        s32 i;
        for (i = 0; i < 4; i++) {
            if (Player_IsEnabled(i) == 0) {
                continue;
            }
            id = field_04;
            if (id != (s32)GetPlayerRoom(i)) {
                continue;
            }
            JGeometry::TVec3<f32> pos;
            pos.set(*(const JGeometry::TVec3<f32>*)GetPlayerPosition(i));
            JGeometry::TBox2<f32> box(rect);
            JGeometry::TBox2<f32> playerBox(-12.0f + pos.x, -28.0f + pos.y - pos.z, 12.0f + pos.x, 12.0f + pos.y - pos.z);
            if (box.intersect(playerBox)) {
                fn_802397B4((f32*)&rect, field_04, field_198);
                return;
            }
        }
    }
}

/* --- 0x801F33C4: tick the actor's move-to-target (field_30 - field_0C) ------ */
extern "C" void fn_801F33C4(Actor* a) {
    a->field_17D = 0;
    if ((s32)a->field_174 > 0) {
        a->field_174 -= 1;
        JGeometry::TVec3<f32> tmp;
        JGeometry::TVec3<f32> v(*(JGeometry::TVec3<f32>*)&a->field_30);
        v -= *(JGeometry::TVec3<f32>*)&a->field_0C;
        tmp = v;
        if (PSVECMag(&tmp) >= a->field_184) a->field_174 = 0;
    } else if (a->field_17C != 0) {
        a->field_0C.x = a->field_30.x;
        a->field_0C.y = a->field_30.y;
        a->field_04 = a->field_178;
        a->field_17C = 0;
        a->field_17D = 1;
        a->field_174 = a->field_180;
    }
}

/* --- 0x801F285C: pick the collision slot overlapping the actor's bounds ------
 * Retail evaluates the actor's four world-rect corners into FPRs and only
 * writes the frame at the end of the block: the loads are 0x6c,0x10,0x64,0x14,
 * 0x68,0xc,0x60 and the stores land as rect[3],rect[1],rect[0],rect[2].  Four
 * plain `rect[i] = a->field_x + ...;` statements compile to four compute/store
 * pairs instead (the 71 % body), so the corners are expressed as named
 * temporaries, declared in the order 0,3,2,1 - that reproduces retail's load
 * order, FPR assignment (f1/f2/f0/f4/f2/f5/f0) and store order exactly.
 *
 * The d test is written `if (d >= 0) { ... } else { ... }` because retail lays
 * the fn_8023B9CC branch out first and branches FORWARD (`blt`) to the
 * fn_8023B8E4 call; the same applies to fn_8023B848/fn_8023B768 below.
 *
 * The frame is 0x40 with no FPR save, stmw r27 .. r31: a, b, c and the result
 * stay in callee-saved GPRs across the four helper calls.
 *
 * Known residue (see the report): this compiler places the four parameter
 * copies and the `r = -1` init as one run right after `stmw` and issues the
 * rectangle loads afterwards, where retail interleaves them through the float
 * chain (mr r30,r3 lands after `lfs f4,0x14`; mr r31,r4 after `fsubs f1,f1,f4`
 * ...) and hoists the first two loads above the LR/GPR saves.  Everything else
 * - float order, store order, control flow, call order and the frame - is
 * exact. */

/* --- 0x801F285C: pick the collision slot overlapping the actor's bounds ------ */
extern "C" s32 Actor_FindOverlappingPlayer(const Actor* a, f32* b, u32* c, u32 e, const s32 d) {
    JGeometry::TBox2<f32> bounds;
    bounds.set(a->field_60 + a->field_0C.x,
               a->field_64 + a->field_0C.y - a->field_0C.z,
               a->field_68 + a->field_0C.x,
               a->field_6C + a->field_0C.y - a->field_0C.z);
    u32 id;
    s32 r = -1;
    f32 out8[2];
    if (d >= 0) {
        if (fn_8023B9CC(d, (f32*)&bounds, a->field_04, out8, e)) r = d;
    } else {
        r = fn_8023B8E4((f32*)&bounds, a->field_04, out8);
    }
    if (r == -1) {
        if (d >= 0) {
            if (fn_8023B848(d, (f32*)&bounds, a->field_04, out8)) r = d;
        } else {
            r = fn_8023B768((f32*)&bounds, a->field_04, out8);
        }
        if (r != -1 && c != 0) c[0] = 0;
    } else if (c != 0) {
        if (fn_80233DA4(r)) c[0] = 0;
        else c[0] = 1;
    }
    if (r != -1) {
        id = a->field_04;
        u8* manager = (u8*)GetAreaManager();
        if (manager[id + 0x131df] == 0) {
            if (__fabs(a->field_0C.z - ((f32*)GetPlayerPosition(r))[2]) > lbl_8053F748) r = -1;
        }
    }
    if (b != 0) {
        b[0] = out8[0];
        b[1] = out8[1];
    }
    return r;
}
#pragma scheduling reset
/* ==== integrated from actor-wip ==== */

// Movement test used by several actors' v17: returns 1 if `pos` in `room` is blocked, by another actor's hit
// rect or by the map tile there. Walkable tile kinds pass; ledge-like tiles (kinds 0x10-0x13, tiles 0x140-0x15F)
// pass too but start a 120-frame countdown in *cooldown, during which every point passes. Kinds 0x25/0x26/0x22
// depend on area manager state.
extern "C" u32 Actor_IsBlockedAtWithCooldown(Actor* actor, s32 room, s32 pos, s32* cooldown) {
    if (*cooldown == 0) {
        s32 region = actor->field_198;
        void* hitRects = fn_8020D58C();
        u8 listIndex = static_cast<u8*>(hitRects)[1];
        if (fn_8020D6AC(static_cast<u8*>(hitRects) + listIndex * 0x784 + 4, room, reinterpret_cast<f32*>(pos), region, 0) != 0) {
            return 1;
        }
        s32 kind = getMapCellType(pos, room);
        s32 tile = getMapTileId(pos, room);
        if (tile == 0x230 || tile == 0x231) {
            return 0;
        }
        if (kind != 0x0 && kind != 0x4 && kind != 0x5 && kind != 0x6 && kind != 0x7 && kind != 0x2 && kind != 0x3 &&
            kind != 0x50 && kind != 0xe && kind != 0xc && kind != 0x27 && kind != 0x28 && kind != 0x29 &&
            kind != 0x2a && kind != 0x2b && kind != 0x2c && kind != 0x2d && kind != 0x2e && kind != 0x2f &&
            kind != 0x20 && kind != 0xd && kind != 0x39 && kind != 0x3a && kind != 0x3b && kind != 0x4c &&
            kind != 0x4d && kind != 0x4e && kind != 0x4f && kind != 0x24) {
            if ((u32)(kind - 0x10) <= 3 || (tile >= 0x140 && tile <= 0x15f)) {
                if (tile != 0x146 && tile != 0x147 && tile != 0x148 && tile != 0x159 && tile != 0x15a && tile != 0x15b) {
                    *cooldown = 120;
                    return 0;
                }
            }
            if (tile == 0x3a || tile == 0x3d) {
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
    } else {
        *cooldown = *cooldown - 1;
    }
    return 0;
}

/* ==== integrated from actor-wip ==== */

/* --- 0x801F4F28: slot 7 of the vtable, the per-frame actor update --------- */

/* 0x19660d/0x3c6ef35f is the fast LCG the retail code keeps at
 * gGameContext+0xB4; the caller only ever wants the [0,1) mantissa field. */
static inline f32 v07Rand01() {
    u32* s = (u32*)((u8*)gGameContext + GAME_RNG_SEED);
    *s = *s * 0x19660du + 0x3c6ef35fu;
    u32 a = (*s >> 9) | 0x3f800000u;
    return *(f32*)&a - 1.0f;
}

/* Bounds-check the two record indices, then test the packed flag word.  The
 * two out-of-range cases each assign the result separately (rather than a
 * single shared `ok = 0`) - that is what puts the two `li r0, 0` blocks in
 * front of the value computation. */
static inline s32 v07FlagTest() {
    s32 x = *(s32*)(lbl_80529DEC + SHARED_STAGE);
    s32 y = *(s32*)(lbl_80529DEC + SHARED_STAGE_PART);
    s32 ok;
    if (x < 0 || x > 7) {
        ok = 0;
    } else if (y < 0 || y > 3) {
        ok = 0;
    } else {
        u32 f = *(u32*)(gSaveSlots + 0x28 + 0xc8 * *(s32*)(gSaveSlots + 0x10));
        u32 b = (1u << (y + x * 4));
        ok = (b & f) != 0;
    }
    return ok;
}

/* Slot 7 is the base actor's per-frame update: gate on the global mode flags,
 * occasionally spawn a "CRTL" actor next to it, refresh the two particles at
 * field_C0's scale, advance the current particle record, then run the
 * field_BC-dependent common update and detach.  Note that `idx` has to be
 * declared before `handle`: MWCC hands callee-saved GPRs out in declaration
 * order, and retail has the index in r30 and the handle in r29. */
void Actor::v07() {
    if (((u8*)gGameContext)[0x7e] != 0 && field_1A8 == 1 &&
        fn_801F7A6C(GetActorPool()) == 1) {
        SpawnRupee(field_04, &field_0C, 0);
    } else if ((s32)field_18C != 0 && ((u8*)gGameContext)[0x7e] != 0 &&
               ((u8*)gGameContext)[0x7f] != 0 && (u8)fn_802DE814() == 0 &&
               v07FlagTest() != 0 && v07Rand01() < 0.2f && field_10C >= 0 &&
               field_10C < 4 && fn_8022F340(field_10C) == fn_801CCDA4() &&
               ActorPool_FindFirstOfType(GetActorPool(), 0x4352544c) < 0) {
        Actor_CreateByID(GetActorPool(), (u32)0x4352544c, field_04, (f32*)&field_0C, (u32)0, -1, -1);
    } else if ((s32)field_18C != 0) {
        Actor_SpawnPrizeDrops(this);
    }

    s32 idx;
    s32 handle = SpawnParticleEffect(field_04, &field_0C, lbl_8046A00C[field_C0], 0x172, 1, 1, 0, 0, 1);
    SpawnParticleEffect(field_04, &field_0C, lbl_8046A00C[field_C0], 0x173, 1, 1, 0, 0, 1);
    idx = field_10C;
    if (idx >= 0 && idx < 4) {
        fn_8013C830(GetParticleSystem(), idx, handle);
        if ((u8)IsPlayerLinked(field_10C) != 0) {
            field_10C = GetPlayerLinkTargetIndex(field_10C);
        }
        if ((s32)field_FC == 1) {
            fn_802359A4(field_10C, fn_802357E0(field_10C));
            s32 d = fn_802357E0(field_10C);
            fn_801F6718(GetActorPool(), field_10C, field_04, &field_0C, d, 0);
        }
        fn_80235B68(field_10C, field_198);
    }
    if ((s32)field_BC == 3 || (s32)field_BC == 4) {
        Actor_PlaySound(this, 0x400f0, 0);
    } else {
        Actor_PlaySound(this, 0x40003, 0);
    }
    detach();
}

/* ==== integrated from actor-wip ==== */

/* --- slot 8 (0x801F4E0C) --------------------------------------------------
 * The frozen slot-8 placeholder in Actor.h is `void v08()`, but retail's body
 * reads a pointer (r4) and two floats (f1/f2); the literal mangled name keeps
 * the target symbol while allowing the real argument shape. */

extern "C" void v08__5ActorFv(Actor* a, void* p, f32 dx, f32 dy) {
    a->field_D8 = 0;
    a->field_188 = 0x12c;
    JGeometry::TVec3<f32> v(*(JGeometry::TVec3<f32>*)&a->field_0C);
    v.x += dx;
    v.y += dy;
    SpawnParticleEffect(a->field_04, &v, lbl_8053F774, 0x6d, (u32)p, 0, 0, 0, 1);
    SpawnParticleEffect(a->field_04, &v, lbl_8053F774, 0x6a, (u32)p, 0, 0, 0, 1);
    SpawnParticleEffect(a->field_04, &v, lbl_8053F774, 0x6b, (u32)p, 0, 0, 0, 1);
    SpawnParticleEffect(a->field_04, &v, lbl_8053F774, 0x6c, (u32)p, 0, 0, 0, 1);
    fn_80134DE4(gGameContext, 0x12c, 0);
}

/* --- 0x801F2B7C ----------------------------------------------------------
 * Build the actor's world rect from its position and half-extents, test every
 * collision slot against it, and drive the surviving slots' events.  Returns
 * the 4-bit mask of slots that passed.
 * The slot test is Actor_GetOverlappingPlayerMask, inlined. */

extern "C" u8 Actor_HitOverlappingPlayers(Actor* a, s32 b, s32 c, void* d) {
    u8 mask = Actor_GetOverlappingPlayerMask(a, c);
    if (mask != 0) {
        JGeometry::TBox2<f32> rect;
        rect.set(a->field_60 + a->field_0C.x,
                 a->field_64 + a->field_0C.y - a->field_0C.z,
                 a->field_68 + a->field_0C.x,
                 a->field_6C + a->field_0C.y - a->field_0C.z);
        f32 cx = 0.5f * (rect.i.x - rect.f.x) + rect.f.x;
        f32 cz = 0.5f * (rect.i.y - rect.f.y) + rect.f.y;
        for (s32 i = 0; i < 4; i++) {
            if ((mask & (1 << i)) == 0) {
                continue;
            }
            f32 tmp[3];
            f32 v[3];
            f32 out[2];
            u8 ok = 0;
            if (GetPlayerRoom(i) < 8 && (s32)a->field_04 == 8) {
                ok = 1;
            }
            if (ok) {
                v[0] = cx;
                v[1] = cz;
                v[2] = lbl_8053F740;
                Area_GbaToTvPos(v, tmp);
                out[0] = tmp[0];
                out[1] = tmp[1];
            } else {
                out[0] = cx;
                out[1] = cz;
            }
            if (b == -100) {
                b = a->field_114;
            }
            HitPlayerGroup(i, b, out, d);
        }
    }
    return mask;
}






/* --- 0x801EE8F4: ... ----------------------------------------------------- */

inline void atu5SetVec3f(register const f32* src, register f32* dst) {
    register f32 xy, z;
    // clang-format off
    __asm {
        psq_l  xy, 0(src), 0, 0
        lfs    z,  8(src)
        psq_st xy, 0(dst), 0, 0
        stfs   z,  8(dst)
    }
    // clang-format on
}

/* The manager keeps two 4-float tables: slots 0..7 live at +0xCC and slots
 * 8..15 at +0xDC.  Each call re-reads the manager, i.e. retail calls
 * GetAreaManager() once per element it touches. */
inline f32* warpRect(s32 idx) {
    u8* m = (u8*)GetAreaManager();
    return (f32*)(idx < 8 ? m + 0xcc : m + 0xdc);
}

/* --- 0x801EE24C: warp the actor onto the manager's "WARP" entry ------------
 * Walks the manager's WARP list for the first live entry whose kind matches
 * this actor, then offsets field_0C by that entry's side table.  Returns 0
 * when the list holds no such entry. */
extern "C" u32 fn_801EE24C(Actor* a) {
    struct Rect { f32 x, y, w, h; };
    struct Mgr {
        u8 pad[0xcc];
        Rect tv;
        Rect gba;
        Rect& rect(s32 room) { return room < 8 ? tv : gba; }
    };
    u32 code = 0x57415250; /* 'WARP' */
    s32 i = -1;
    u32 st;
    for (;;) {
        i = ActorPool_FindNextOfType(GetActorPool(), code, i);
        if (i < 0) {
            goto fail;
        }
        u8* e = (u8*)ActorPool_GetByHandle(GetActorPool(), i);
        if (e == 0) {
            continue;
        }
        if ((s32)a->field_04 != *(s32*)(e + 4)) {
            continue;
        }
        st = *(u32*)(e + 0x90);
        if ((u8)st != 8) {
            continue;
        }
        break;
    }
    JGeometry::TVec3<f32> pos = *(JGeometry::TVec3<f32>*)&a->field_0C;
    s32 slot = (st >> 24) & 7;
    if (slot != 0) {
        slot += 7;
    }
    pos.x -= ((Mgr*)GetAreaManager())->rect(a->field_04).x;
    pos.y -= ((Mgr*)GetAreaManager())->rect(a->field_04).y;
    pos.x += ((Mgr*)GetAreaManager())->rect(slot).x;
    pos.y += ((Mgr*)GetAreaManager())->rect(slot).y;
    pos.z = 200.0f;
    *(JGeometry::TVec3<f32>*)&a->field_0C = pos;
    a->field_04 = slot;
    return 1;

fail:
    return 0;
}

s32 DirectionToAngle(u32 x);
u8 lbl_8052EBC0[];
f32 lbl_8053F740;


/* --- 0x801F11B4: teleport the actor onto its spawn point -------------------
 * Only runs while the actor's bounds are still degenerate (a spawn marker);
 * once v17 accepts the spot it re-seeds field_0C from field_18, nudges it by
 * field_98's entry in the manager's trig table and - if that spot is outside
 * the manager's rect - resets the actor onto field_24. */
extern "C" int fn_801F11B4(Actor* a) {
    int result = 0;
    if (a->field_88 - a->field_7C.y > 0.0f) {
        if (a->field_8C - a->field_7C.z > 0.0f) {
            if ((u8)a->v17((int)a->field_04, (f32*)&a->field_0C) != 0) {
                a->field_0C.x = a->field_18.x;
                a->field_0C.y = a->field_18.y;
                s16 angle = DirectionToAngle(a->field_98);
                u32 idx = (u16)(angle - 0x8000) >> 5;
                f32 cos = sincosTable___5JMath[idx].cos;
                f32 dx = sincosTable___5JMath[idx].sin;
                f32 dy = cos *= lbl_8053F7A4;
                dx *= lbl_8053F7A4;
                a->field_0C.x += dx;
                a->field_0C.y += dy;
                f32* rect = warpRect((s32)a->field_04);
                bool inside = a->field_0C.x >= rect[0] && a->field_0C.y >= rect[1] &&
                                a->field_0C.x < rect[2] && a->field_0C.y < rect[3];
                if (!inside) {
                    a->field_04 = a->field_08;
                    *(JGeometry::TVec3<f32>*)&a->field_0C = *(JGeometry::TVec3<f32>*)&a->field_24;
                    *(JGeometry::TVec3<f32>*)&a->field_18 = *(JGeometry::TVec3<f32>*)&a->field_24;
                }
                result = 1;
            }
        }
    }
    return result;
}

/* --- 0x801EE558: direction and distance to the nearest player ---------------
 * field_1AC holds the actor's copy of the four players' positions, filled by
 * fn_801F32F4.  JMathInlineVEC / JGeometry helpers are inlined verbatim: the
 * floating point register allocation depends on their declared register
 * order, so they are reproduced exactly rather than included. */

namespace {
inline void blkSubtract(register const Vec* vec1, register const Vec* vec2, register Vec* dst) {
    register f32 v1xy, v2xy, dxy, v1z, v2z, dz;
    // clang-format off
    __asm {
        psq_l     v1xy, 0(vec1), 0, 0
        psq_l     v2xy, 0(vec2), 0, 0
        ps_sub    dxy, v1xy, v2xy
        psq_st    dxy, 0(dst), 0, 0

        psq_l     v1z,   8(vec1), 1, 0
        psq_l     v2z,   8(vec2), 1, 0
        ps_sub    dz, v1z, v2z
        psq_st    dz,  8(dst), 1, 0
    }
    // clang-format on
}
inline void blkScale(register const Vec* src, register Vec* dst, register f32 scalar) {
    register f32 vxy, vz, rxy, rz;
    // clang-format off
    __asm {
        psq_l       vxy, 0(src), 0, 0
        psq_l       vz,  8(src), 1, 0
        ps_muls0    rxy, vxy, scalar
        psq_st      rxy, 0(dst), 0, 0
        ps_muls0    rz,  vz,  scalar
        psq_st      rz,  8(dst), 1, 0
    }
    // clang-format on
}
inline f32 blkSquareMag(register const Vec* src) {
    register f32 xy, z, ret;
    // clang-format off
    __asm {
        psq_l xy, 0(src), 0, 0
        ps_mul xy, xy, xy
        lfs z, 8(src)
        ps_madd ret, z, z, xy
        ps_sum0 ret, ret, xy, xy
    }
    // clang-format on
    return ret;
}
inline f32 blkInvSqrt(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = 0.5f * y * (3.0f - (x * (y * y)));
    return y;
}
inline f32 blkSqrt(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = 0.5f * y * (3.0f - (x * (y * y)));
    return x * y;
}
} // namespace

static inline u8 ee8f4_eq(s32 a, s32 b) { return a == b; }
static inline u8 ee8f4_t(Actor* a, s32 i) {
    u8 t = 0;
    if (GetPlayerRoom(i) < 8 && (s32)a->field_04 == 8) {
        t = 1;
    }
    return t;
}

#pragma opt_common_subs on
extern "C" void Actor_GetNearestPlayerDir(Actor* actor, Vec* outDirection, f32* outDistance, int onlyPlayer) {
    // Finds the player nearest to the actor, and gives the flat unit direction and the distance to them.
    // onlyPlayer is a player number from 1 to 4 to look at just that one, or 0 for all.
    // Either output may be null. If no player qualifies, the direction is +y and the distance 1.
    JGeometry::TVec3<f32> nearest;
    JGeometry::TVec3<f32> actorPos;
    actorPos.x = actor->mPos.x;
    actorPos.y = actor->mPos.y;
    actorPos.z = actor->mPos.z;
    nearest.x = 0.0f;
    nearest.y = 1.0f;
    nearest.z = 0.0f;
    f32 nearestDistSq = nearest.squared();
    actorPos.y = actor->mPos.y - actor->mPos.z; // height moves the actor up the screen

    bool first = true;
    for (int player = 0; player < 4; player++) {
        if (onlyPlayer != 0) {
            player = onlyPlayer - 1;
        }
        if (Player_IsEnabled(player)) { // is playing
            bool sameArea = false;
            // An actor in room 8 also sees players in the rooms before it.
            if (ee8f4_eq(GetPlayerRoom(player), (s32)actor->mRoom) || ee8f4_t(actor, player)) {
                sameArea = true;
            }
            // Skip players who are linked behind another, out of health, or in the middle of a leap.
            if (sameArea && !fn_8022F478(player) && !fn_80236B50(player) && !fn_8022D534(player)) {
                JGeometry::TVec3<f32> toPlayer;
                toPlayer.sub(*(JGeometry::TVec3<f32>*)&actor->field_1AC[player], actorPos);
                if (first) {
                    first = false;
                    nearestDistSq = toPlayer.squared();
                    nearest.set(toPlayer);
                } else {
                    f32 distSq = toPlayer.squared();
                    if (distSq < nearestDistSq) {
                        nearestDistSq = distSq;
                        nearest.set(toPlayer);
                    }
                }
            }
        }
        if (onlyPlayer != 0) {
            break;
        }
    }

    if (outDirection != 0) {
        nearest.z = 0.0f;
        if (outDistance != 0) {
            *outDistance = ((JGeometry::TVec3<f32>*)outDirection)->normalize(nearest);
        } else {
            ((JGeometry::TVec3<f32>*)outDirection)->normalize(nearest);
        }
    } else if (outDistance != 0) {
        *outDistance = JGeometry::TUtilf::sqrt(nearestDistSq);
    }
}
/* --- 0x801F0E34: publish/refresh the four slot-sound entries ---------------
 * Dispatch on `code` (0x30000-based slot ids) to re-arm one of the four
 * slot-sound entries, then resolve and publish the actor's slot state.  The
 * second half is written as a small helper that this compiler inlines: that
 * (not statement order) is what reproduces retail's callee-saved allocation
 * (z=r31, code=r30, a=r29, loop index / slot pointer = r28), and keeping
 * `mgr` in a local in the last branch reproduces retail's `cmpw r4, r0`
 * operand order.  Residue: retail defers the `stw r28` prologue save past the
 * body's first load, we emit it in the prologue group (99.06 %, 1 instr). */
namespace ATU3 {

/* Tail half: resolve one slot and publish it (retail has this inlined). */
static s32 slotTail(Actor* a, u32 code, u32 z) {
    u8* p = (u8*)Registry_GetSlotValueOrFallback(
        *reinterpret_cast<void**>(static_cast<u8*>(
            *reinterpret_cast<void**>(static_cast<u8*>(gGameContext) + 4)) + 8),
        a->field_19C);
    p[0x44] = ((s32)a->field_04 >= 8);
    if (fn_802D7804(GetAreaManager(), a->field_04, 0x800) != 0) {
        p[0x45] = 0;
    } else if ((s32)a->field_04 < 8) {
        if (fn_802D7948(GetAreaManager()) == 1) {
            p[0x45] = 2;
        } else {
            p[0x45] = 0;
        }
    } else if ((s32)a->field_04 == 8) {
        p[0x45] = 3;
    } else {
        void* mgr = GetAreaManager();
        if ((s32)a->field_04 < *(s32*)(static_cast<u8*>(mgr) + 0x54)) {
            if (fn_802D7948(GetAreaManager()) == 1) {
                p[0x45] = 2;
            } else {
                p[0x45] = 1;
            }
        } else {
            p[0x45] = 2;
        }
    }
    u32 buf = code;
    return fn_80456334(p, &buf, z);
}

/* Plays sound `soundId` at an actor. In GBA rooms (8+) it plays nothing unless the
 * actor is on screen, and four sounds (0x30004/09/22/4b) instead raise a
 * per-player level (fn_803037D4) for each enabled player who can see the actor. */
extern "C" s32 Actor_PlaySound(const Actor* actor, u32 soundId, u32 arg) {
    if ((s32)actor->field_04 >= 8) {
        if (!fn_8022BB48(actor->field_04, (Vec*)&actor->field_0C)) {
            return 0;
        }
    }
    if ((s32)actor->field_04 >= 8) {
        if (((u8*)gGameContext)[0x7e] != 0 || ((((u32)((u8*)gGameContext)[0x83]) & 3) != 2)) {
            if (soundId - 0x30000 == 9) {
                for (s32 player = 0; player < 4; player++) {
                    if (fn_8022BC38(player, actor->field_04, (Vec*)&actor->field_0C) == 0) {
                        continue;
                    }
                    if (fn_8030381C(player) == 0) {
                        continue;
                    }
                    if ((((u8*)gGameContext)[0x82] & (u8)(1 << player)) == 0) {
                        continue;
                    }
                    fn_803037D4(player, 8);
                }
                return 0;
            } else if (soundId - 0x30000 == 4) {
                for (s32 player = 0; player < 4; player++) {
                    if (fn_8022BC38(player, actor->field_04, (Vec*)&actor->field_0C) == 0) {
                        continue;
                    }
                    if (fn_8030381C(player) == 0) {
                        continue;
                    }
                    if ((((u8*)gGameContext)[0x82] & (u8)(1 << player)) == 0) {
                        continue;
                    }
                    fn_803037D4(player, 0xb);
                }
                return 0;
            } else if (soundId - 0x30000 == 0x22) {
                for (s32 player = 0; player < 4; player++) {
                    if (fn_8022BC38(player, actor->field_04, (Vec*)&actor->field_0C) == 0) {
                        continue;
                    }
                    if (fn_8030381C(player) == 0) {
                        continue;
                    }
                    if ((((u8*)gGameContext)[0x82] & (u8)(1 << player)) == 0) {
                        continue;
                    }
                    fn_803037D4(player, 7);
                }
                return 0;
            } else if (soundId - 0x30000 == 0x4b) {
                for (s32 player = 0; player < 4; player++) {
                    if (fn_8022BC38(player, actor->field_04, (Vec*)&actor->field_0C) == 0) {
                        continue;
                    }
                    if (fn_8030381C(player) == 0) {
                        continue;
                    }
                    if ((((u8*)gGameContext)[0x82] & (u8)(1 << player)) == 0) {
                        continue;
                    }
                    fn_803037D4(player, 8);
                }
                return 0;
            }
        }
    }
    return slotTail((Actor*)actor, soundId, arg);
}
}  // namespace ATU3

/* --- 0x801EE8F4: ... ----------------------------------------------------- */

static inline f32 ee8f4_invsqrt(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = 0.5f * y * (3.0f - (x * (y * y)));
    return y;
}

static inline f32 ee8f4_sqrt(f32 x) {
    if (x <= 0.0f) {
        return x;
    }
    f32 y = __frsqrte(x);
    y = 0.5f * y * (3.0f - (x * (y * y)));
    return x * y;
}

static inline void ee8f4_scale(Vec* src, Vec* dst, register f32 scalar) {
    register f32 vxy, vz, rxy, rz;
    register f32* sp = (f32*)src;
    register f32* dp = (f32*)dst;
    // clang-format off
    __asm {
        psq_l    vxy, 0(sp), 0, 0
        psq_l    vz,  8(sp), 1, 0
        ps_muls0 rxy, vxy, scalar
        psq_st   rxy, 0(dp), 0, 0
        ps_muls0 rz,  vz,  scalar
        psq_st   rz,  8(dp), 1, 0
    }
    // clang-format on
}

static inline f32 ee8f4_sqmag(Vec* v) {
    register f32 xy, z, t, s;
    register f32* p = (f32*)v;
    // clang-format off
    __asm {
        psq_l   xy, 0(p), 0, 0
        ps_mul  t, xy, xy
        lfs     z, 8(p)
        ps_madd s, z, z, t
        ps_sum0 s, s, t, t
    }
    // clang-format on
    return s;
}

static inline f32 ee8f4_sqmag2(Vec* v) {
    register f32 s, xy, z;
    register f32* p = (f32*)v;
    // clang-format off
    __asm {
        psq_l   xy, 0(p), 0, 0
        ps_mul  xy, xy, xy
        lfs     z, 8(p)
        ps_madd s, z, z, xy
        ps_sum0 s, s, xy, xy
    }
    // clang-format on
    return s;
}



extern "C" void fn_801EE8F4(Actor* a, Vec* outDir, f32* outLen, s32 n) {
    Vec best;
    Vec ref;
    ref.x = a->field_0C.x;
    ref.y = a->field_0C.y;
    ref.z = a->field_0C.z;
    best.x = 0.0f;
    best.y = 0.0f;
    best.z = 0.0f;
    ref.y = a->field_0C.y - a->field_0C.z;

    u8 first = 1;
    f32 bestLen;

    s32 i = 0;
    while (i < 4) {
        if (n != 0) {
            i = n - 1;
        }
        if (Player_IsEnabled(i)) {
s32 id = (s32)a->field_04; u8 same = 0; if (ee8f4_eq(GetPlayerRoom(i), id) || ee8f4_t(a, i)) { same = 1; }
            if (same && !fn_80230188(i) && !Player_IsGrabbed(i) && !fn_8022F478(i) &&
                !fn_80236B50(i) && !fn_8022D534(i)) {
                Vec d;
                {
                    register f32* p1 = (f32*)&ref;
                    register f32* p2 = (f32*)&a->field_1AC[i];
                    register f32* dst = (f32*)&d;
                    register f32 az, ez, axy, exy, dxy, dz;
                    // clang-format off
                    __asm {
                        psq_l  axy, 0(p1), 0, 0
                        psq_l  az,  8(p1), 1, 0
                        psq_l  exy, 0(p2), 0, 0
                        psq_l  ez,  8(p2), 1, 0
                        ps_sub dxy, exy, axy
                        ps_sub dz,  ez,  az
                        psq_st dxy, 0(dst), 0, 0
                        psq_st dz,  8(dst), 1, 0
                    }
                    // clang-format on
                }
                if (first) {
                    first = 0;
                    bestLen = ee8f4_sqmag(&d);
                    best = d;
                } else {
                    f32 l = ee8f4_sqmag(&d);
                    if (l < bestLen) {
                        bestLen = l;
                        best = d;
                    }
                }
            }
        }
        if (n != 0) {
            break;
        }
        i++;
    }

    if (outDir != 0) {
        best.z = 0.0f;
        if (outLen != 0) {
            f32 l2 = ee8f4_sqmag2(&best);
            f32 len;
            if (l2 <= lbl_8053F748 * lbl_80539D44[0]) {
                outDir->z = 0.0f;
                outDir->y = 0.0f;
                outDir->x = 0.0f;
                len = 0.0f;
            } else {
                f32 s = ee8f4_invsqrt(l2);
                ee8f4_scale(&best, outDir, s);
                len = s * l2;
            }
            *outLen = len;
        } else {
            f32 l2 = ee8f4_sqmag2(&best);
            if (l2 <= lbl_8053F748 * lbl_80539D44[0]) {
                outDir->z = 0.0f;
                outDir->y = 0.0f;
                outDir->x = 0.0f;
            } else {
                f32 s = ee8f4_invsqrt(l2);
                ee8f4_scale(&best, outDir, s);
            }
        }
    } else {
        if (outLen != 0) {
            *outLen = ee8f4_sqrt(bestLen);
        }
    }
}

extern "C" s32 fn_80236228(u32 i);
extern "C" s32 fn_80237774(u32 i);
extern "C" s32 ClassifyBamAngleToQuadrant(u32 ang);
extern "C" f32 lbl_8053F754;
extern "C" f32 lbl_8053F770;
#pragma opt_propagation off
extern "C" void Actor_FindNearestPlayer(void* unused, s32 idx, u16* angOut, s32* quadOut, f32* distOut, s32* idxOut, s32 sel, s32 mode) {
    struct Rect { f32 x, y, w, h; };
    struct Mgr {
        u8 pad[0xcc];
        Rect tv;
        Rect gba;
        Rect& rect(s32 room) { return room < 8 ? tv : gba; }
    };
    u16 ang;
    s32 bestPri2;
    s32 bestPri1;
    register s32 bestIdx;
    Actor* a = ActorPool_GetByHandle(GetActorPool(), idx);
    f32 bestDist = lbl_8053F754;
    ang = 0;
    bestPri2 = -1;
    bestPri1 = -1;
    bestIdx = -1;
    s32 i;
    i = 0;

    if (a == 0) {
        if (quadOut != 0) {
            *quadOut = -1;
        }
        if (idxOut != 0) {
            *idxOut = -1;
        }
        return;
    }
    if (mode == 2) {
        i = sel;
    }
    for (; i < 4; i++) {
        s32 cls;
        f32 dx;
        f32 dy;

        if (i < 0) break;
        cls = 0;
        if (GetPlayerRoom(i) < 8 && (s32)a->field_04 == 8) {
            cls = 2;
        } else {
            s32 room = a->field_04;
            if (room == GetPlayerRoom(i)) {
                cls = 1;
            }
        }
        if (!Player_IsEnabled(i)) continue;
        if (fn_80230188(i)) continue;
        if (Player_IsGrabbed(i)) continue;
        if (cls == 0) continue;
        if (fn_8022F478(i)) continue;
        if (fn_80236B50(i)) continue;
        if (fn_8022D534(i)) continue;

        if (cls == 1) {
            dx = a->field_0C.x - ((f32*)GetPlayerPosition(i))[0];
            dy = a->field_0C.y - ((f32*)GetPlayerPosition(i))[1];
        } else {
            Rect box = ((Mgr*)GetAreaManager())->rect(GetPlayerRoom(i));
            dx = a->field_0C.x - (((f32*)GetPlayerPosition(i))[0] - box.x);
            dy = a->field_0C.y - (((f32*)GetPlayerPosition(i))[1] - box.y);
        }

        if (mode == 0 || mode == 2) {
            if (lbl_8053F754 == bestDist) {
                bestDist = fn_801EEC98_sqrt(dx * dx + dy * dy);
                f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
                ang = (u16)(s32)(angle * lbl_8053F770);
                bestIdx = i;
            } else if (bestDist > fn_801EEC98_sqrt(dx * dx + dy * dy)) {
                bestDist = fn_801EEC98_sqrt(dx * dx + dy * dy);
                f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
                ang = (u16)(s32)(angle * lbl_8053F770);
                bestIdx = i;
            }
        }
        if (mode == 1 || mode == 3) {
            if (!(mode == 3 && i == sel) && bestPri1 < fn_80236228(i)) {
                bestPri1 = fn_80236228(i);
                bestDist = fn_801EEC98_sqrt(dx * dx + dy * dy);
                f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
                ang = (u16)(s32)(angle * lbl_8053F770);
                bestIdx = i;
            }
        }
        if (mode == 4 || mode == 5) {
            if (!(mode == 5 && i == sel) && bestPri2 < fn_80237774(i)) {
                bestPri2 = fn_80237774(i);
                bestDist = fn_801EEC98_sqrt(dx * dx + dy * dy);
                f32 angle = JMath::atanTable_.atan2_(-dx, -dy);
                ang = (u16)(s32)(angle * lbl_8053F770);
                bestIdx = i;
            }
        }
        if (mode == 2) {
            break;
        }
    }

    if (bestIdx < 0) {
        if (quadOut != 0) {
            *quadOut = -1;
        }
        if (idxOut != 0) {
            *idxOut = -1;
        }
    } else {
        if (angOut != 0) {
            *angOut = ang;
        }
        if (quadOut != 0) {
            *quadOut = ClassifyBamAngleToQuadrant(ang);
        }
        if (distOut != 0) {
            *distOut = bestDist;
        }
        if (idxOut != 0) {
            *idxOut = bestIdx;
        }
    }
}
#pragma opt_propagation reset
/* --- 0x801F52A4 ----------------------------------------------------------
 * Slot-8 prize spawner: rolls the shared LCG twice, uses the configured table
 * entry for a->field_18C to pick a name/count, then spawns local[0+i] actors
 * (local[4+i] name) per row and scatters each one on a ring. */

#pragma opt_strength_reduction off
// When a defeated actor rolls under its drop chance, pick one of eight prizes from its drop-table
// row and spawn it at the actor's ground position: hearts (HART) or rupees (RUPY, param = kind),
// up to two kinds, several of a kind scattered around a circle.
extern "C" void Actor_SpawnPrizeDrops(const Actor* a) {
    JGeometry::TVec3f spawnPos;
    JGeometry::TVec3f scatterPos;
    u32 name[2];
    u32 param[2];
    u32 count[2];
    u32 n;
    u32* paramIt;
    u32* nameIt;
    u32* countIt;
    int i;
    u32 j;
    s32 id;

    if (!(ActorRand37AC((unsigned int*)gGameContext, 0x19660D, 1.0f) < gPrizeDropChance[a->mDropTable])) return;
    name[0] = lbl_8053F728;
    name[1] = lbl_8053F72C;
    param[0] = lbl_80543F40;
    param[1] = lbl_80543F44;
    count[0] = lbl_80543F48;
    count[1] = lbl_80543F4C;

    switch (((u32(*)[8])gPrizeDropTable)[a->mDropTable][(s32)(8.0f * ActorRand37AC((unsigned int*)gGameContext, 0x19660D, 1.0f))]) {
    case 1:
        name[0] = 'HART';
        count[0] = 1;
        break;
    case 2:
        name[0] = 'HART';
        count[0] = 2;
        break;
    case 3:
        name[0] = 'RUPY';
        count[0] = 1;
        break;
    case 4:
        name[0] = 'RUPY';
        count[0] = 1;
        param[0] = 1;
        break;
    case 5:
        name[0] = 'RUPY';
        count[0] = 1;
        param[0] = 2;
        break;
    case 6:
        name[0] = 'RUPY';
        count[0] = 1;
        param[0] = 3;
        break;
    case 7:
        name[0] = 'RUPY';
        count[0] = 1;
        param[0] = 4;
        break;
    case 8:
        name[0] = 'RUPY';
        count[0] = 1;
        param[0] = 5;
        break;
    case 9:
        name[0] = 'RUPY';
        count[0] = 5;
        break;
    case 10:
        name[0] = 'RUPY';
        count[0] = 10;
        break;
    case 11:
        name[0] = 'RUPY';
        count[0] = 5;
        param[0] = 1;
        break;
    case 12:
        name[0] = 'RUPY';
        count[0] = 10;
        param[0] = 1;
        break;
    case 13:
        name[0] = 'RUPY';
        count[0] = 20;
        name[1] = 'RUPY';
        count[1] = 20;
        param[1] = 1;
        break;
    }
    paramIt = param;
    nameIt = name;
    countIt = count;
    for (i = 0; i < 2 && *nameIt != 'NULL'; paramIt++, nameIt++, countIt++, i++) {
        n = *countIt;
        *paramIt |= 0x261e00;
        f32 spread = 360.0f * (f32)i;
        for (j = 0; j < n; j++) {
            spawnPos.set(a->mPos.x, a->mPos.y - a->mPos.z, 0.0f);
            id = Actor_CreateByID(GetActorPool(), *nameIt, a->mRoom, (f32*)&spawnPos, *paramIt, -1, -1);
            if (id >= 0 && *countIt > 1) {
                void* prize = ActorPool_GetByHandle(GetActorPool(), id);
                if (prize != 0) {
                    JGeometry::setTVec3f(&spawnPos.x, &scatterPos.x);
                    f32 angle = spread / (f32)*countIt;
                    f32 absAngle = angle;
                    if (absAngle < 0.0f) {
                        absAngle = -absAngle;
                    }
                    scatterPos.x += lbl_8053F7B0 *
                            sincosTable___5JMath[((s32)(lbl_8053F7E0 * absAngle) & 0x7ff)].cos;
                    f32 sinAngle;
                    if (angle < 0.0f) {
                        sinAngle = -sincosTable___5JMath[((s32)(lbl_8053F7E4 * angle) & 0x7ff)].sin;
                    } else {
                        sinAngle = sincosTable___5JMath[((s32)(lbl_8053F7E0 * angle) & 0x7ff)].sin;
                    }
                    scatterPos.y += lbl_8053F7B0 * sinAngle;
                    JGeometry::setTVec3f(&scatterPos.x, (f32*)((u8*)prize + 0xc));
                }
            }
        }
    }
}
#pragma opt_strength_reduction reset
/* ==== atu7 Actor_SweepTerrainCollision (append block) ==== */
static inline void ATU7_setTVec3f(register const f32* src, register f32* dst) {
    register f32 xy, z;
    __asm {
        psq_l  xy, 0(src), 0, 0
        lfs    z,  8(src)
        psq_st xy, 0(dst), 0, 0
        stfs   z,  8(dst)
    }
}
extern f32 lbl_8053F7A8;
/* Walks from f18 towards f0C in steps clamped to the box p80 until the hit test passes. */
#pragma opt_lifetimes on
// Sweeps an actor's collision box from startPos toward targetPos in sub-tile steps,
// stopping at the first terrain hit and outputting the resolved position and normal.
extern "C" u8 Actor_SweepTerrainCollision(Actor* actor, RoomId room, const JGeometry::TVec3f& targetPos, const JGeometry::TVec3f& startPos, const JGeometry::TBox2f& bounds, f32* outPos, f32* outNormal, u32 checkCorners) {
    JGeometry::TVec3f pos;
    JGeometry::TVec3f step;
    pos = startPos;
    u8 stepping = 1;
    u32 collided = 0;
    f32 width = bounds.f.x - bounds.i.x;
    f32 height = bounds.f.y - bounds.i.y;
    if (width > 0.01f && height > 0.01f) {
        f32 negMaxStep, maxStep;
        if (width < height) height = width;
        maxStep = height;
        if (maxStep > 8.0f) maxStep = 8.0f;
        maxStep -= 0.01f;
        maxStep *= 0.5f;
        negMaxStep = -maxStep;
        while (stepping != 0) {
            u8 reachedX = 0;
            u8 reachedY = 0;
            step.sub(targetPos, pos);
            if (step.x > maxStep) {
                step.y = step.y * (maxStep / step.x);
                step.x = maxStep;
            } else if (step.x < negMaxStep) {
                step.y = step.y * (negMaxStep / step.x);
                step.x = negMaxStep;
            } else {
                reachedX = 1;
            }
            if (step.y > maxStep) {
                step.x = step.x * (maxStep / step.y);
                step.y = maxStep;
            } else if (step.y < negMaxStep) {
                step.x = step.x * (negMaxStep / step.y);
                step.y = negMaxStep;
            } else {
                reachedY = 1;
            }
            if (reachedX != 0 && reachedY != 0) {
                pos.set(targetPos);
                stepping = 0;
            } else {
                pos.add(step);
            }
            if (Actor_ResolveTerrainBox(actor, room, (Vec*)&pos, (void*)&bounds, outNormal, checkCorners) != 0) {
                collided = 1;
                stepping = 0;
                if (outPos != 0) {
                    outPos[0] = pos.x;
                    outPos[1] = pos.y;
                    outPos[2] = pos.z;
                }
            }
        }
    }
    return collided;
}
#pragma opt_lifetimes reset




// Draws an actor's shadow on the ground below it. `shadow` is an ActorShadow type
// with flags, `actorDraw` the options the actor itself is drawn with (or null).
// ACTOR_SHADOW_SPRITE darkens and flattens the actor's own sprite, given either as
// frame `spriteFrame` of `spriteFile` or as `texture`; other types use kage_sob.bin.
extern "C" void Actor_DrawShadow(s32 room, const f32* pos, const u8* actorDraw, u32 shadow, u8* spriteFile, u32 spriteFrame, u8* texture) {
    const SpriteDrawParam* actorParam = (const SpriteDrawParam*)actorDraw;
    s32 frame;
    if ((s32)shadow == ACTOR_SHADOW_NONE) {
        return;
    }
    if (room >= ACTOR_TV_ROOM_COUNT) {
        return;
    }
    // Byte 0x131df + room: the room is seen from the side.
    u8* roomManager = (u8*)GetAreaManager();
    if (roomManager[room + 0x131df] != 0) {
        return;
    }
    s32 terrain;
    s32 shadowType = shadow & ACTOR_SHADOW_TYPE_MASK;
    terrain = Map_GetTerrainAtPosition((void*)pos, 0);
    // No shadow on these kinds of terrain; one area allows it on the last of them.
    u8 canDraw = 1;
    s32 excludedCount = 3;
    if (fn_802DEB58() != 0) {
        excludedCount = 2;
    }
    for (s32 i = 0; i < excludedCount; i++) {
        if ((u16)terrain == lbl_8053F730[i]) {
            canDraw = 0;
            break;
        }
    }
    if (canDraw == 0) {
        return;
    }
    f32 scaleX;
    SpriteDrawParam param;
    f32 mtx[3][4];
    JGeometry::TVec3<f32> spritePos;
    JGeometry::TVec3<f32> terrainPos;
    JGeometry::TVec3<f32> shadowPos;
    param.mColor0.rgba = -1;
    param.mColor1.rgba = -1;
    for (u8 i = 0; i < 0x10; i++) {
        param.mPalettes[i] = i;
    }
    f32 height = pos[2];
    bool isAboveGround = height > 0.0f;
    param.mColor0.rgba = -1;
    param.mColor1.rgba = 0;
    param.mMatrix = 0;
    param.mLayer = 0;
    param.mSubLayer = 0;
    param.mPaletteBank = 0;
    param.field_1F = 1;
    param.field_20 = 1;
    param.field_21 = 0;
    param.field_22 = 0;
    param.field_23 = 0;
    param.field_24 = 0;
    param.field_25 = 0;
    param.mZCompare = 1;
    param.mZFunc = 3;
    param.mZUpdate = 1;
    param.mAlphaUpdate = 0;
    param.mAlphaRef = 0;
    param.field_30 = -1;
    param.mBlendMode = 0;
    param.field_38 = 2;
    // The shadow gets fainter as the actor rises, down to an alpha of 159.
    param.mColor0.channel[3] = 0xdf;
    if (isAboveGround) {
        f32 faded = (f32)param.mColor0.channel[3] - 0.5f * height;
        f32 alpha = 159.0f >= faded ? 159.0f : faded;
        param.mColor0.channel[3] = (u8)(s32)alpha;
    }
    if (actorParam != 0) {
        if ((shadow & ACTOR_SHADOW_FADE_WITH_ACTOR) != 0) {
            param.mColor0.channel[3] = (u8)((param.mColor0.channel[3] * actorParam->mColor0.channel[3]) / 0xff);
        }
        param.mLayer = actorParam->mLayer;
        param.mSubLayer = actorParam->mSubLayer;
    }
    --param.mSubLayer;
    param.mZFunc = 1;
    param.mAlphaRef = param.mColor0.channel[3] >> 1;
    if ((u16)terrain == 0x39 && shadowType == 0 && 0.0f == pos[2]) {
        // Standing on terrain 0x39: an animated sprite replaces the shadow.
        u32 frameCounter = *(u32*)((u8*)*(void**)((u8*)gGameContext + 4) + 0x34);
        param.mSubLayer++;
        u32 step = (frameCounter >> 2) & 3;
        frame = lbl_8053F738[step] + 0x18f;
        terrainPos.set(pos[0], 0.1f + pos[1], pos[2]);
        if (room < ACTOR_TV_ROOM_COUNT) {
            EffResMgr* resources = (EffResMgr*)*(void**)((u8*)gGameContext + GAME_UI_ARCHIVE);
            void* sprite = (void*)resources->load('SOB ', lbl_8046A020); // enemy_both2_sob.bin
            Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), &terrainPos, sprite, frame, &param, 1.0f, 1.0f);
        }
    } else if (shadowType == ACTOR_SHADOW_SPRITE) {
        spritePos.set(pos[0], pos[1], -5.0f);
        PSMTXScale(mtx, 0.9f, 0.5f, 0.5f);
        if (actorParam != 0) {
            f32 (*actorMtx)[4] = actorParam->mMatrix;
            if (actorMtx != 0) {
                f32 x = actorMtx[0][3];
                f32 y = actorMtx[1][3];
                f32 z = actorMtx[2][3];
                PSMTXConcat(mtx, actorMtx, mtx);
                mtx[0][3] = x;
                mtx[1][3] = y;
                mtx[2][3] = z;
            }
        }
        param.mColor0.channel[0] = 0;
        param.mColor0.channel[1] = 0;
        param.mColor0.channel[2] = 0;
        param.mColor1.channel[0] = 0x28;
        param.mColor1.channel[1] = 0x28;
        param.mColor1.channel[2] = 0x28;
        param.mColor1.channel[3] = 0;
        param.mMatrix = mtx;
        if (spriteFile != 0) {
            if (room < ACTOR_TV_ROOM_COUNT) {
                EffResMgr* resources = (EffResMgr*)*(void**)((u8*)gGameContext + GAME_UI_ARCHIVE);
                void* sprite = (void*)resources->load('SOB ', spriteFile);
                Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), &spritePos, sprite, spriteFrame, &param, 1.0f, 1.0f);
            }
        } else {
            if (room < ACTOR_TV_ROOM_COUNT) {
                fn_802F745C(*(void**)((u8*)gGraphicsMgr + 0x20), &spritePos, texture, &param);
            }
        }
    } else {
        scaleX = lbl_80469FA8[shadowType];
        shadowPos.set(pos[0], pos[1], 0.0f);
        if (room < ACTOR_TV_ROOM_COUNT) {
            EffResMgr* resources = (EffResMgr*)*(void**)((u8*)gGameContext + GAME_UI_ARCHIVE);
            void* sprite = (void*)resources->load('SOB ', lbl_8046A034); // kage_sob.bin
            Map_DrawSpriteFrame(*(void**)((u8*)gGraphicsMgr + 0x20), &shadowPos, sprite, shadowType, &param, scaleX, 1.0f);
        }
    }
}

#pragma opt_lifetimes on
extern "C" void Actor_DrawTexture(Actor* __restrict actor, void* texture, const void* drawSettings, u32 mask, f32 dx, f32 dy, f32 dz) {
    // Draw the TV texture at an offset with the current hit flash or defeat tint.
    if ((s32)actor->mRoom >= ACTOR_TV_ROOM_COUNT) return;
    if (actor->field_138 == 0) Actor_DrawShadow(actor->mRoom, (f32*)&actor->mPos, (u8*)drawSettings, mask, 0, 0, (u8*)texture);
    UnkDrawRec draw;
    *reinterpret_cast<u32*>(&draw.field_10) = -1;
    *reinterpret_cast<u32*>(&draw.field_14) = -1;
    for (u8 i = 0; i < 0x10; ++i) draw.field_00[i] = i;
    *reinterpret_cast<u32*>(&draw.field_10) = -1;
    *reinterpret_cast<u32*>(&draw.field_14) = 0;
    draw.field_18 = 0;
    draw.field_1C = 0;
    draw.field_1D = 0;
    draw.field_1E = 0;
    draw.field_1F = 1;
    draw.field_20 = 1;
    draw.field_21 = 0;
    draw.field_22 = 0;
    draw.field_23 = 0;
    draw.field_24 = 0;
    draw.field_25 = 0;
    draw.field_26 = 1;
    draw.field_28 = 3;
    draw.field_2C = 1;
    draw.field_2D = 0;
    draw.field_2E = 0;
    draw.field_30 = -1;
    draw.field_34 = 0;
    draw.field_38 = 2;
    if ((s32)actor->mHitTimer > 0) {
        if (drawSettings) draw = *reinterpret_cast<const UnkDrawRec*>(drawSettings);
        s32 duration = actor->mHitDuration;
        s32 remaining = actor->mHitTimer;
        s32 flashEnd = duration - ACTOR_HIT_FLASH_FRAMES;
        if (remaining > flashEnd || duration < ACTOR_HIT_FLASH_FRAMES) {
            s32 brightness;
            if (duration < ACTOR_HIT_FLASH_FRAMES) brightness = remaining * 255 / duration;
            else brightness = (remaining - flashEnd) * 255 / ACTOR_HIT_FLASH_FRAMES;
            if ((s32)actor->mKnockbackMode == 2) {
                brightness = (s32)((f32)brightness - lbl_8053F790 * actor->mPos.z);
                brightness = brightness <= 0 ? 0 : brightness;
            }
            if ((s32)actor->mHitType == 5) {
                draw.field_14 += brightness;
                draw.field_15 += brightness >> 1;
            } else {
                draw.field_14 += brightness;
                draw.field_15 += brightness;
                draw.field_16 += brightness;
            }
        }
        if (((JGeometry::TVec3<f32>*)&actor->mVel)->squared() > lbl_8053F774) draw.field_30 = 8;
    } else {
        if (drawSettings) draw = *reinterpret_cast<const UnkDrawRec*>(drawSettings);
        else draw.field_30 = actor->field_150;
        if (actor->field_138) draw.field_18 = actor->field_138;
        if (actor->mDefeatTimer > 0) {
            draw.field_14 = 200;
            draw.field_15 = 65;
        }
    }
    JGeometry::TVec3<f32> pos;
    pos = *(JGeometry::TVec3<f32>*)&actor->mPos;
    pos.x += dx;
    pos.y += dy;
    pos.z += dz;
    if ((s32)actor->mRoom < ACTOR_TV_ROOM_COUNT) fn_802F745C(*(void**)((u8*)gGraphicsMgr + 0x20), &pos, texture, &draw);
}
#pragma opt_lifetimes reset
/* --- 0x801F02BC: build the actor's hit/query record and submit it ----------
 * The record handed to Actor_DrawSprite is either the caller's (p4, byte 0x13 must
 * be set) or a fixed template; the actor's kind (field_04) decides whether the
 * record path runs (kind <= 8) or the collision-manager path (kind >= 8).  A
 * kind of exactly 8 runs both.  The record is 0x3C bytes: 7 words, 11 bytes,
 * one word, 3 bytes, 3 words. */

#pragma opt_propagation off
// Draw the actor sprite on the TV and update its GBA sprite with hit-stun flicker and offset.
extern "C" void Actor_DrawSobSprite(const Actor* actor, char* spriteKey, void* frame, const Rec* drawOptions, void* shadowOptions, s32 transformMode, u8 spriteKind, f32 scaleX, f32 scaleY) {
    if (drawOptions != 0 && ((u8*)drawOptions)[0x13] == 0) {
        return;
    }
    if ((s32)actor->mRoom <= 8) {
        if (transformMode != 0) {
            f32 scaleMatrix[3][4];
            switch (transformMode) {
            case 2:
                PSMTXScale(scaleMatrix, lbl_8053F774, lbl_8053F774, lbl_8053F74C);
                break;
            case 1:
            default:
                PSMTXScale(scaleMatrix, lbl_8053F7A0, lbl_8053F7A0, lbl_8053F7A0);
                break;
            }
            if (drawOptions != 0) {
                Rec scaledOptions;
                scaledOptions.w00 = drawOptions->w00;
                scaledOptions.w04 = drawOptions->w04;
                scaledOptions.w08 = drawOptions->w08;
                scaledOptions.w0c = drawOptions->w0c;
                scaledOptions.w10 = drawOptions->w10;
                scaledOptions.w14 = drawOptions->w14;
                scaledOptions.w18 = *(volatile u32*)&drawOptions->w18;
                scaledOptions.b1c = drawOptions->b1c;
                scaledOptions.b1d = drawOptions->b1d;
                scaledOptions.b1e = drawOptions->b1e;
                scaledOptions.b1f = drawOptions->b1f;
                scaledOptions.b20 = drawOptions->b20;
                scaledOptions.b21 = drawOptions->b21;
                scaledOptions.b22 = drawOptions->b22;
                scaledOptions.b23 = drawOptions->b23;
                scaledOptions.b24 = drawOptions->b24;
                scaledOptions.b25 = drawOptions->b25;
                scaledOptions.b26 = drawOptions->b26;
                scaledOptions.w28 = drawOptions->w28;
                scaledOptions.b2c = drawOptions->b2c;
                scaledOptions.b2d = drawOptions->b2d;
                scaledOptions.b2e = drawOptions->b2e;
                scaledOptions.w30 = drawOptions->w30;
                scaledOptions.w34 = drawOptions->w34;
                scaledOptions.w38 = drawOptions->w38;
                if (drawOptions->w18 != 0) {
                    PSMTXConcat((void*)drawOptions->w18, scaleMatrix, scaleMatrix);
                }
                scaledOptions.w18 = (u32)scaleMatrix;
                Actor_DrawSprite((Actor*)actor, spriteKey, frame, &scaledOptions, shadowOptions, scaleX, scaleY);
            } else {
                DrawRec defaultOptions;
                defaultOptions.w18 = scaleMatrix;
                Actor_DrawSprite((Actor*)actor, spriteKey, frame, &defaultOptions, shadowOptions, scaleX, scaleY);
            }
        } else {
            Actor_DrawSprite((Actor*)actor, spriteKey, frame, drawOptions, shadowOptions, scaleX, scaleY);
        }
    }
    if ((s32)actor->mRoom >= 8) {
        s32 hitTimer = actor->mHitTimer;
        s32 hitDuration;
        u8 visible = 1;
        u8 gbaMode = 0;
        JGeometry::TVec3f spritePosition = *(JGeometry::TVec3f*)&actor->mPos;
        if (hitTimer > 0) {
            hitDuration = actor->mHitDuration;
            if (hitTimer > hitDuration - 0x19 || hitDuration < 0x19) {
                if (hitTimer & 2) {
                    visible = 0;
                } else if (hitTimer & 4) {
                    spritePosition.x = spritePosition.x + lbl_8053F774;
                } else {
                    spritePosition.x = spritePosition.x - lbl_8053F774;
                }
            }
        } else if ((s32)actor->field_E0 > 0) {
            gbaMode = 1;
        }
        if (visible) {
            if (spriteKey[0xa] == 0x32) {
                Actor_SyncSpriteToGba(actor->field_198, actor->mRoom, &spritePosition, frame, transformMode != 0, 2, -1, spriteKind, gbaMode, 0);
            } else {
                fn_80307AC8(actor->field_198, actor->mRoom, &spritePosition, frame, transformMode, gbaMode, -1);
            }
        }
    }
}
#pragma opt_propagation reset
/* v09__5ActorFv - 100% (objdiff, functionRelocDiffs=none). Body from the v09 handover run.
 * The three source properties that matter: the loop start value is its own variable
 * (retail's li r4,0 / li r4,2 / mr r30,r4), the rand seed is read through a struct, and
 * the Vec components are written through an inline setter so MWCC evaluates the three
 * rand calls right-to-left while still colouring the FPRs as retail does. */
extern "C" void SpriteMgr_AddWarpEffect(void* handle, f32* pos, f32 a, f32 b, s32 c, s32 d);
extern "C" void fn_801F6884();
extern "C" s32 Actor_Spawn(void* mgr, u32 tag, u32 id, f32* pos, s32 n);
extern "C" void fn_80138B7C(void* mgr);
extern "C" void Sound_StopBgm(void* a, u32 b);

struct V09Rng { u8 pad[GAME_RNG_SEED]; u32 seed; };
inline void v09Set(Vec* v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
inline f32 v09Rand01() {
    V09Rng* r = (V09Rng*)gGameContext;
    r->seed = r->seed * 1664525u + 1013904223u;
    u32 bits = (r->seed >> 9) | 0x3F800000;
    return *(f32*)&bits - 1.0f;
}

extern "C" u32 v09__5ActorFv(Actor* actor, f32 offsetX, f32 offsetY, f32 spread) {
    // Play defeat effects until the timer expires, then scatter rewards and record the defeat.
    if (actor->mDefeatTimer == -1) {
        return 0;
    }
    actor->mDefeatTimer = actor->mDefeatTimer - 1;
    if ((actor->mDefeatTimer & 7) == 0) {
        Vec pos;
        atu5SetVec3f((const f32*)&actor->mPos, (f32*)&pos);
        f32 halfSpread = 0.5f * spread;
        pos.x = pos.x + (offsetX + (spread * v09Rand01() - halfSpread));
        pos.y = pos.y + (offsetY + (spread * v09Rand01() - halfSpread));
        SpawnParticleEffect(actor->mRoom, &pos, 1.0f, 0x68, 2, 0, 0, 0, 1);
        SpawnParticleEffect(actor->mRoom, &pos, 1.0f, 0x69, 2, 0, 0, 0, 1);
    }
    if ((actor->mDefeatTimer & 0x1F) == 0) {
        Actor_PlaySound(actor, 0x30001, 0);
    }
    if (actor->mDefeatTimer == 0) {
        if ((s32)actor->mRoom < 8) {
            SpriteMgr_AddWarpEffect(*(void**)((u8*)gGraphicsMgr + 0x20), (f32*)&actor->mPos, 1.0f, 1.0f, 2, 0);
        }
        SpawnParticleEffect(actor->mRoom, (f32*)&actor->mPos, 0.3f, 0x59, 0, 0, 0, 0, 1);
        SpawnParticleEffect(actor->mRoom, (f32*)&actor->mPos, 0.375f, 0x5A, 1, 0, 0, 0, 1);
        SpawnParticleEffect(actor->mRoom, (f32*)&actor->mPos, 0.375f, 0x5B, 1, 0, 0, 0, 1);
        Actor_PlaySound(actor, 0x30001, 0);
        GetActorPool();
        fn_801F6884();
        Vec pos;
        atu5SetVec3f((const f32*)&actor->mPos, (f32*)&pos);
        Actor_CreateByID(GetActorPool(), (u32)'GOLD', actor->mRoom, (f32*)&actor->mPos, (u32)0x50, -1, -1);
        s32 firstDrop = 0;
        if (actor->mActorId == 'BWRT') {
            if (actor->field_90 == 1) {
                firstDrop = 2;
            }
        }
        for (s32 i = firstDrop; i < 5; i++) {
            pos.x = actor->mPos.x;
            pos.y = actor->mPos.y;
            pos.z = actor->mPos.z;
            s32 dropParam = (i < 1) ? 7 : 4;
            s32 handle = Actor_Spawn(GetActorPool(), 'RUPY', actor->mRoom, (f32*)&pos, dropParam);
            if (handle >= 0) {
                Actor* drop = (Actor*)ActorPool_GetByHandle(GetActorPool(), handle);
                if (actor->mActorId == 'FGAN') {
                    Vec velocity;
                    v09Set(&velocity, 2.0f - 4.0f * v09Rand01(), 0.5f - v09Rand01(), 3.0f * v09Rand01() + 3.0f);
                    atu5SetVec3f((const f32*)&velocity, (f32*)&drop->mVel);
                } else if (actor->mActorId == 'BOIC') {
                    Vec velocity;
                    v09Set(&velocity, 2.0f - 4.0f * v09Rand01(), -5.0f, 0.0f);
                    atu5SetVec3f((const f32*)&velocity, (f32*)&drop->mVel);
                } else {
                    Vec velocity;
                    v09Set(&velocity, 2.0f - 4.0f * v09Rand01(), 2.0f - 4.0f * v09Rand01(), 3.0f * v09Rand01() + 3.0f);
                    atu5SetVec3f((const f32*)&velocity, (f32*)&drop->mVel);
                }
            }
        }
        actor->field_11C = 0;
        s32 defeatBit = actor->field_16C;
        if (defeatBit != -1) {
            fn_802D7704(GetAreaManager(), defeatBit, actor->field_1A8, actor->mRoom);
        } else {
            fn_802D766C(GetAreaManager(), actor->field_1A8, actor->mRoom);
        }
        if ((actor->mActorId == 'BWRT' && actor->field_90 == 1) || actor->mActorId == 'GROK') {
            fn_80138B7C(gGameContext);
        } else {
            Sound_StopBgm(gSoundMgr, 0x3C);
        }
    }
    return 1;
}

/* --- 0x801F5E34: the TU's compiler-generated `__sinit` ----------------------
 * 548 B / 137 instructions whose only job is to register nine weak
 * JASPoolAllocObject<T>::memPool_ objects via __register_global_object (each
 * preceded by a `Guard == 0` check, a base-pool construct and a guard store).
 * MWCC emits the whole function from the nine object *definitions* below, so
 * none of it is written by hand.  The types are placeholders (the real nine T
 * are the audio/JAI pool types, owned by the audio units - see
 * docs/game/sinit.md 5): a type's identity only names the pool/guard/dtor
 * symbols, never the emitted instructions.  ~JASMemPool is deliberately only
 * *declared*, so this TU references the shared weak deleting dtors exactly the
 * way retail does instead of emitting nine private 0x54-byte copies (which
 * would also add nine extab entries).  The base construct is the inline
 * JASMemPool<T>::JASMemPool() : JASGenericMemPool(), so MWCC folds it and each
 * entry calls JASGenericMemPool::JASGenericMemPool (0x80028974) directly.
 * Layout notes: the DestructorChain nodes are at +0x0C*i off r31, i.e. this TU
 * contributes no statics of its own before the nine (retail delta 0), and the
 * chain array is lbl_804CAAD8 in the split. */
struct JASGenericMemPool {
    /* 0x00 */ void* mRunner;
    /* 0x04 */ s32 mFreeMemCount;
    /* 0x08 */ s32 mTotalMemCount;
    /* 0x0C */ u32 mUsedMemCount;
    JASGenericMemPool();
    ~JASGenericMemPool();
};

template <typename T>
struct JASMemPool : public JASGenericMemPool {
    JASMemPool() : JASGenericMemPool() {}
    ~JASMemPool();
};

template <typename T>
struct JASPoolAllocObject {
    static JASMemPool<T> memPool_;
};

struct Atu2PoolObj1 { u8 x[80]; };
struct Atu2PoolObj2 { u8 x[592]; };
struct Atu2PoolObj3 { u8 x[268]; };
struct Atu2PoolObj4 { u8 x[64]; };
struct Atu2PoolObj5 { u8 x[100]; };
struct Atu2PoolObj6 { u8 x[712]; };
struct Atu2PoolObj7 { u8 x[948]; };
struct Atu2PoolObj8 { u8 x[832]; };
struct Atu2PoolObj9 { u8 x[16]; };

template <> JASMemPool<Atu2PoolObj1> JASPoolAllocObject<Atu2PoolObj1>::memPool_;
template <> JASMemPool<Atu2PoolObj2> JASPoolAllocObject<Atu2PoolObj2>::memPool_;
template <> JASMemPool<Atu2PoolObj3> JASPoolAllocObject<Atu2PoolObj3>::memPool_;
template <> JASMemPool<Atu2PoolObj4> JASPoolAllocObject<Atu2PoolObj4>::memPool_;
template <> JASMemPool<Atu2PoolObj5> JASPoolAllocObject<Atu2PoolObj5>::memPool_;
template <> JASMemPool<Atu2PoolObj6> JASPoolAllocObject<Atu2PoolObj6>::memPool_;
template <> JASMemPool<Atu2PoolObj7> JASPoolAllocObject<Atu2PoolObj7>::memPool_;
template <> JASMemPool<Atu2PoolObj8> JASPoolAllocObject<Atu2PoolObj8>::memPool_;
template <> JASMemPool<Atu2PoolObj9> JASPoolAllocObject<Atu2PoolObj9>::memPool_;


/* --- 0x801F06F0: build the per-actor draw/light request --------------------
 * The only caller (0x801F02BC) passes, as p4, a 0x3C-byte record describing
 * the pending attachment/light: either one of its own stack records or its
 * own p4 unchanged.  p2 is the actor-ish node drawn by the renderer, p3 is
 * forwarded straight through, f6/f7 are the two render factors.
 *
 * The record layout below was recovered from the paired loads/stores the two
 * whole-record copies expand into (4 words, 8 bytes, 1 word, 10 bytes, 1 byte,
 * 1 word, 3 bytes, 3 words).
 *
 * p4 is declared const so MWCC hoists the record loads above the destination
 * stores (retail schedules the copy that way).  The `s32 d8` local mirrors the
 * hoisted field_D8 load retail keeps live across the record's default init. */
#include "Game/ActorDrawRec.h"

/* 0x30-byte matrix handed to PSMTXConcat. */
struct UnkMtx30 {
    u32 w[0xC];
};

extern "C" {
void PSMTXIdentity(void* m);

extern void* gGraphicsMgr;
}

class UnkDrawObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual u32 v4(u32 fourcc, void* p);
};

// Draw an actor sprite with its transform and flash tint, with separate handling for room 8.
extern "C" void Actor_DrawSprite(Actor* __restrict actor, void* spriteKey, void* frame, const void* drawOptions, void* shadowOptions, f32 scaleX, f32 scaleY) {
    if (static_cast<s32>(actor->field_04) > 8) {
        return;
    }
    if (actor->field_138 == 0) {
        Actor_DrawShadow(actor->field_04, (f32*)&actor->field_0C, (u8*)const_cast<void*>(drawOptions), (u32)shadowOptions, (u8*)spriteKey,
                        (u32)frame, (u8*)0);
    }

    UnkDrawRec drawParams;
    *reinterpret_cast<u32*>(&drawParams.field_10) = -1;
    *reinterpret_cast<u32*>(&drawParams.field_14) = -1;
    for (u8 i = 0; i < 0x10; i++) {
        drawParams.field_00[i] = i;
    }
    *reinterpret_cast<u32*>(&drawParams.field_10) = -1;
    *reinterpret_cast<u32*>(&drawParams.field_14) = 0;
    drawParams.field_18 = 0;
    drawParams.field_1C = 0;
    drawParams.field_1D = 0;
    drawParams.field_1E = 0;
    drawParams.field_1F = 1;
    drawParams.field_20 = 1;
    drawParams.field_21 = 0;
    drawParams.field_22 = 0;
    drawParams.field_23 = 0;
    drawParams.field_24 = 0;
    drawParams.field_25 = 0;
    drawParams.field_26 = 1;
    drawParams.field_28 = 3;
    drawParams.field_2C = 1;
    drawParams.field_2D = 0;
    drawParams.field_2E = 0;
    drawParams.field_30 = -1;
    drawParams.field_34 = 0;
    drawParams.field_38 = 2;

    if (static_cast<s32>(actor->field_D8) > 0) {
        if (drawOptions != 0) {
            drawParams = *reinterpret_cast<const UnkDrawRec*>(drawOptions);
        }
        if (static_cast<s32>(actor->field_D8) > static_cast<s32>(actor->field_DC) - 25 ||
            static_cast<s32>(actor->field_DC) < 25) {
            s32 amount;
            if (static_cast<s32>(actor->field_DC) < 25) {
                amount = (static_cast<s32>(actor->field_D8) * 0xff) / static_cast<s32>(actor->field_DC);
            } else {
                amount = ((static_cast<s32>(actor->field_D8) - (static_cast<s32>(actor->field_DC) - 25)) * 0xff) / 25;
            }
            if (static_cast<s32>(actor->field_F8) == 2) {
                amount = static_cast<s32>(static_cast<f32>(amount) - 6.0f * actor->field_0C.z);
                amount = amount <= 0 ? 0 : amount;
            }
            if (static_cast<s32>(actor->field_FC) == 5) {
                drawParams.field_14 += amount;
                drawParams.field_15 += amount >> 1;
            } else {
                drawParams.field_14 += amount;
                drawParams.field_15 += amount;
                drawParams.field_16 += amount;
            }
        }
    } else {
        if (drawOptions) {
            drawParams = *reinterpret_cast<const UnkDrawRec*>(drawOptions);
        } else {
            drawParams.field_30 = actor->field_150;
        }
        if (actor->field_138 != 0) {
            if (drawParams.field_18 != 0) {
                UnkMtx30 transform;
                PSMTXIdentity(&transform);
                u32 actorTransform = actor->field_138;
                transform = *reinterpret_cast<UnkMtx30*>(drawParams.field_18);
                PSMTXConcat(&transform, (void*)actorTransform, &transform);
                drawParams.field_18 = reinterpret_cast<u32>(&transform);
            } else {
                drawParams.field_18 = actor->field_138;
            }
        }
    }

    if (static_cast<s32>(actor->field_04) < 8) {
        /* The inner test duplicates the outer one; retail emits the (dead but
         * present) extra `bge` this produces, so it is kept deliberately. */
        if (static_cast<s32>(actor->field_04) < 8) {
            UnkDrawObj* resources =
                *reinterpret_cast<UnkDrawObj**>(static_cast<u8*>(gGameContext) + GAME_UI_ARCHIVE);
            u32 spriteData = resources->v4('SOB ', spriteKey);
            Map_DrawSpriteFrame(*reinterpret_cast<void**>(static_cast<u8*>(gGraphicsMgr) + 0x20),
                        &actor->field_0C, (void*)spriteData, (u32)frame, &drawParams, scaleX, scaleY);
        }
    } else if (static_cast<s32>(actor->field_04) == 8 && static_cast<u8*>(spriteKey)[6] != 'g') {
        u8* roomManager = static_cast<u8*>(GetAreaManager());
        JGeometry::TVec3<f32> position(*(JGeometry::TVec3<f32>*)&actor->field_0C);
        position.x += *reinterpret_cast<f32*>(roomManager + 0xCC);
        position.y += *reinterpret_cast<f32*>(roomManager + 0xD0);
        Actor_DrawSpriteShadow(spriteKey, frame, reinterpret_cast<f32*>(&position), &drawParams);
    }
}
