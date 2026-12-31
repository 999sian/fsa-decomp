// BZBR_80144134: .text 0x80144134-0x8014529C (actor BZBR)
// Function bodies adapted from EverydaySimpleDev/FSA-Decomp (CC0).
#define GAME_ACTOR_USE_SDK_VEC
#include "Game/RegionalOffsets.h"
#include "Game/Bzbr.h"
#include "types.h"
#include "Game/ItemBase.h"
#include "Game/TlwpDrawParam.h"
#include "JSystem/JGeometry/Vec.h"

extern "C" double sin(double);
extern "C" double cos(double);
extern "C" void Actor_DrawSprite(void* actor, const char* res, s32 id, DrawRec* rec, s32 p5, f32 a, f32 b);
extern "C" void Map_DrawSpriteFrame(void* mgr, void* pos, void* res, s32 id, DrawRec* rec, f32 sx, f32 sy);
extern char lbl_80465B80[];
extern s32 lbl_8049F408[];
extern s32 lbl_8049F418[];
extern char* gGraphicsMgr;
struct BzbrGame;
extern "C" s32 fn_801F3D94(void* a, s32 b);
extern "C" u8 Actor_ResolveTerrainCollision(void* a, f32* out, u32 c);
extern "C" void Actor_PlaySound(void* a, s32 id, s32 z);
extern "C" u16 getMapCellType(void* a, s32 b);
extern "C" s32 fn_8023B004(f32* box, s32 room);
extern "C" u8 fn_8023E854(void);
extern "C" void HitPlayerGroup(s32 i, s32 b, f32* p, s32 n);
extern "C" s32 Actor_FindOverlappingPlayer(void* a, f32* b, u32* c, u32 e, s32 d);
extern "C" u8 fn_801F2FAC(void* a);
extern "C" u32 fn_801F2DB4(void* a, u32 b, u32 c, void* buf);
extern "C" void Actor_GetNearestTargetablePlayerDir(void* a, void* outDir, f32* outLen, s32 n);
extern "C" void Actor_FindNearestPlayer(void* unused, s32 idx, u16* angOut, s32* quadOut, f32* distOut, s32* idxOut, s32 sel, s32 mode);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 Actor_SweepTerrainCollision(void* a, u32 id, void* f0C, void* f18, void* p80, f32* out1, f32* out2, u32 c);
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);
extern const f32 lbl_8053CFDC;
extern const f32 lbl_8053CFD8;
struct BzbrRandom {
    u32 seed;
    f32 get_ufloat_1() {
        union { f32 f; u32 s; } out;
        seed = seed * 0x19660d + 0x3c6ef35f;
        out.s = (seed >> 9) | 0x3f800000;
        return out.f - lbl_8053CFDC;
    }
};
struct BzbrGame { u8 pad[GAME_RNG_SEED]; BzbrRandom rnd; };
extern BzbrGame* gGameContext;
extern const f32 lbl_8053CFE0;
extern const f32 lbl_8053CFE4;
extern const f32 lbl_8053CFE8;
extern const f32 lbl_8053CFEC;
extern const f32 lbl_8053CFF0;
extern const f32 lbl_8053CFF4;
extern const f32 lbl_8053CFF8;
extern const f32 lbl_8053CFFC;
extern const f32 lbl_8053D000;
extern const f32 lbl_8053D004;
extern const f32 lbl_8053D008;
extern const f32 lbl_8053D00C;

// Resource manager at game+0xa4; vtable +0x18 looks a resource up by type and name.
struct BzbrResMgr {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void* get(u32 type, const char* name);
};

// ---- from Game/fn_80144134_dtor.cpp

extern "C" void __dt__5ActorFv(void* this_, int flag);
#ifndef dtor_80084580
#define dtor_80084580(p) (::operator delete(p))
#endif
extern void* lbl_8049F444[];

extern "C" void* fn_80144134(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049F444;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            dtor_80084580(this_);
        }
    }
    return this_;
}

static inline f32 bzbrSin(f32 x) { return sin(x); }
static inline f32 bzbrCos(f32 x) { return cos(x); }
static inline void bzbrRotMtx(f32 m[3][4], f32 ax, f32& ay, f32 az, f32& s) {
    f32 cx;
    f32 sx = bzbrSin(ax);
    f32 sy = bzbrSin(ay);
    f32 sz = bzbrSin(az);
    cx = bzbrCos(ax);
    f32 cy = bzbrCos(ay);
    f32 cz = bzbrCos(az);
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

// Draws the BZBR sprite for its normal, recovery, and spinning states.
extern "C" void fn_80144194(BzbrActor* actor) {
    DrawRec draw;
    f32 scaleMatrix[3][4];
    scaleMatrix[0][3] = 0.0f;
    scaleMatrix[1][3] = 0.0f;
    scaleMatrix[2][3] = 0.0f;
    if (actor->mState == BzbrActor::SPINNING_AWAY) {
        DrawRec spinDraw;
        f32 spinMatrix[3][4];
        f32 zero = 0.0f;
        spinMatrix[0][3] = zero;
        spinMatrix[1][3] = zero;
        spinMatrix[2][3] = zero;
        f32 angle = actor->mSpinAngle;
        f32 scale = actor->mSpinScale;
        bzbrRotMtx(spinMatrix, zero, angle, zero, scale);
        spinDraw.w18 = spinMatrix;
        s32 spriteFrame = lbl_8049F408[actor->mAnimationFrame] + BzbrActor::SPRITE_BASE_FRAME;
        if ((s32)actor->mActor.mRoom < BzbrActor::HANDHELD_ROOM_START) {
            void* spriteResource = (*(BzbrResMgr**)((u8*)gGameContext + GAME_UI_ARCHIVE))->get(BzbrActor::SPRITE_RESOURCE_TYPE, lbl_80465B80);
            Map_DrawSpriteFrame(*(void**)(gGraphicsMgr + 0x20), &actor->mActor.mPos, spriteResource, spriteFrame, &spinDraw, 1.0f, 1.0f);
        }
    } else if (actor->mState != BzbrActor::RECOVERING) {
        f32 scaleY = actor->mScaleY;
        f32 scaleX = actor->mScaleX;
        scaleMatrix[0][0] = scaleX;
        scaleMatrix[0][1] = 0.0f;
        scaleMatrix[0][2] = 0.0f;
        scaleMatrix[1][0] = 0.0f;
        scaleMatrix[1][1] = scaleY;
        scaleMatrix[1][2] = 0.0f;
        scaleMatrix[2][0] = 0.0f;
        scaleMatrix[2][1] = 0.0f;
        scaleMatrix[2][2] = scaleY;
        draw.w18 = scaleMatrix;
        f32 zero = scaleMatrix[0][1];
        if (actor->mActor.mPos.z != zero) {
            draw.w30 = 0x11;
        }
        Actor_DrawSprite(actor, lbl_80465B80, lbl_8049F408[actor->mAnimationFrame] + BzbrActor::SPRITE_BASE_FRAME, &draw, 0, 1.0f, 1.0f);
    } else {
        Actor_DrawSprite(actor, lbl_80465B80, lbl_8049F418[actor->mAnimationFrame] + BzbrActor::SPRITE_BASE_FRAME, 0, 0, 1.0f, 1.0f);
    }
}

extern "C" void SpawnParticleEffect(s32 room, void* pos, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" void detach__5ActorFv(void* this_);
#pragma opt_lifetimes off
extern "C" void fn_8014462C(u8* this_) {
    f32 box[4];
    JGeometry::TVec3<f32> v;
    f32 pt[2];
    f32 pt2[2];
    f32 dist;
    s32 idx;
    s32 quad;
    u16 ang;
    s32 r;
    u8 hit;

    if (fn_801F3D94(this_, 1) != 0) {
        *(f32*)(this_ + 0x258) = lbl_8053CFDC;
        *(f32*)(this_ + 0x25c) = lbl_8053CFDC;
        *(f32*)(this_ + 0x260) = lbl_8053CFDC;
        Actor_ResolveTerrainCollision(this_, 0, 0);
        return;
    }
    if (*(s32*)(this_ + 0x234) > 0) *(s32*)(this_ + 0x234) -= 1;
    if (*(s32*)(this_ + 0x238) > 0) *(s32*)(this_ + 0x238) -= 1;
    if (*(s32*)(this_ + 0x23c) > 0) *(s32*)(this_ + 0x23c) -= 1;
    if (*(s32*)(this_ + 0x240) > 0) *(s32*)(this_ + 0x240) -= 1;
    JGeometry::TVec3<f32>* pos = (JGeometry::TVec3<f32>*)(this_ + 0xc);
    hit = 0;
    *pos += *(JGeometry::TVec3<f32>*)(this_ + 0x3c);

    if (*(s32*)(this_ + 0x230) != 4) {
        if ((s32)getMapCellType(pos, *(s32*)(this_ + 4)) == 0xe) {
            Actor_PlaySound(this_, 0x4001a, 0);
            *(s32*)(this_ + 0x230) = 4;
        } else {
            box[0] = ((f32*)(this_ + 0x60))[0];
            box[1] = ((f32*)(this_ + 0x60))[1];
            box[2] = ((f32*)(this_ + 0x60))[2];
            box[3] = ((f32*)(this_ + 0x60))[3];
            {
                f32 px;
                f32 py;
                py = *(f32*)(this_ + 0x10);
                px = *(f32*)(this_ + 0xc);
                box[0] += px;
                box[1] += py;
                box[2] += px;
                box[3] += py;
            }
            r = fn_8023B004(box, *(s32*)(this_ + 4));
            if (r >= 0 && fn_8023E854() == 0) {
                f32 x1 = box[2];
                f32 x0 = box[0];
                f32 y1 = box[3];
                f32 y0 = box[1];
                pt[0] = lbl_8053CFE0 * (x0 - x1) + x1;
                pt[1] = lbl_8053CFE0 * (y0 - y1) + y1;
                HitPlayerGroup(r, 1, pt, 0xa);
                Actor_PlaySound(this_, 0x4000c, 0);
                *(f32*)(this_ + 0x258) = lbl_8053CFDC;
                *(f32*)(this_ + 0x25c) = lbl_8053CFDC;
                *(f32*)(this_ + 0x260) = lbl_8053CFDC;
                *(s32*)(this_ + 0x244) = 0;
                *(s32*)(this_ + 0x23c) = 4;
                *(f32*)(this_ + 0x3c) = lbl_8053CFD8;
                *(f32*)(this_ + 0x40) = lbl_8053CFD8;
                *(f32*)(this_ + 0x44) = lbl_8053CFD8;
                *(f32*)(this_ + 0x258) = lbl_8053CFDC;
                *(f32*)(this_ + 0x25c) = lbl_8053CFDC;
                *(f32*)(this_ + 0x260) = lbl_8053CFDC;
                *(s32*)(this_ + 0x230) = 3;
            }
            for (r = 0; r < 4; r++) {
                s32 p = Actor_FindOverlappingPlayer(this_, 0, 0, 1, r);
                if (p >= 0) {
                    if (fn_8023E854() == 0) {
                        f32 y = *(f32*)(this_ + 0x10);
                        pt2[0] = *(f32*)(this_ + 0xc);
                        pt2[1] = y;
                        HitPlayerGroup(p, 1, pt2, 0xa);
                        Actor_PlaySound(this_, 0x4000c, 0);
                        if (*(s32*)(this_ + 0x230) != 3) {
                            *(s32*)(this_ + 0x244) = 0;
                            *(s32*)(this_ + 0x23c) = 4;
                            *(f32*)(this_ + 0x3c) = lbl_8053CFD8;
                            *(f32*)(this_ + 0x40) = lbl_8053CFD8;
                            *(f32*)(this_ + 0x258) = lbl_8053CFDC;
                            *(f32*)(this_ + 0x25c) = lbl_8053CFDC;
                            *(f32*)(this_ + 0x260) = lbl_8053CFDC;
                            *(s32*)(this_ + 0x230) = 3;
                        }
                    } else {
                        fn_801F2FAC(this_);
                    }
                }
            }
            fn_801F2DB4(this_, 'NULL', 'NULL', 0);
            hit = Actor_ResolveTerrainCollision(this_, 0, 0);
        }
    }
    switch (*(s32*)(this_ + 0x230)) {
    case 0:
        if (hit != 0 || *(s32*)(this_ + 0x238) == 0) {
            *(s32*)(this_ + 0x238) = (s32)(lbl_8053CFE4 * gGameContext->rnd.get_ufloat_1()) + 0x32;
            Actor_GetNearestTargetablePlayerDir(this_, &v, 0, 0);
            v.scale(lbl_8053CFE8);
            BzbrGame* game = gGameContext;
            *(f32*)(this_ + 0x3c) = v.x + lbl_8053CFE8 * game->rnd.get_ufloat_1();
            game = gGameContext;
            if (game->rnd.get_ufloat_1() < lbl_8053CFE0) {
                *(f32*)(this_ + 0x3c) = *(f32*)(this_ + 0x3c) * lbl_8053CFEC;
            }
            game = gGameContext;
            *(f32*)(this_ + 0x40) = v.y + lbl_8053CFE8 * game->rnd.get_ufloat_1();
            game = gGameContext;
            if (game->rnd.get_ufloat_1() < lbl_8053CFE0) {
                *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x40) * lbl_8053CFEC;
            }
        }
        if (*(u32*)(this_ + 0x90) == 1 && *(s32*)(this_ + 0x240) == 0) {
            ang = 0;
            idx = -1;
            dist = lbl_8053CFD8;
            quad = -1;
            Actor_FindNearestPlayer(this_, *(s32*)(this_ + 0x198), &ang, &quad, &dist, &idx, 0, 0);
            if (quad >= 0) {
                if ((f32)__fabs(((f32*)GetPlayerPosition(idx))[1] - *(f32*)(this_ + 0x10)) < lbl_8053CFF0 ||
                    (f32)__fabs(((f32*)GetPlayerPosition(idx))[0] - *(f32*)(this_ + 0xc)) < lbl_8053CFF0) {
                    if (!Actor_SweepTerrainCollision(this_, *(s32*)(this_ + 4), this_ + 0xc, GetPlayerPosition(idx), this_ + 0x80, 0, 0, 0)) {
                        *(s32*)(this_ + 0x98) = quad;
                        *(s32*)(this_ + 0x230) = 1;
                    }
                }
            }
        }
        break;
    case 1:
        *(f32*)(this_ + 0x44) = lbl_8053CFD8;
        *(f32*)(this_ + 0x40) = lbl_8053CFD8;
        *(f32*)(this_ + 0x3c) = lbl_8053CFD8;
        switch (*(s32*)(this_ + 0x98)) {
        case 0:
            *(s32*)(this_ + 0x244) = 0;
            break;
        case 1:
            *(s32*)(this_ + 0x244) = 2;
            break;
        default:
            *(s32*)(this_ + 0x244) = 1;
            break;
        }
        *(s32*)(this_ + 0x240) = 0x14;
        *(s32*)(this_ + 0x230) = 2;
    case 2:
        if (*(s32*)(this_ + 0x240) != 0) {
            ApproachClamped((f32*)(this_ + 0x258), lbl_8053CFF4, lbl_8053CFF8, lbl_8053CFFC);
            ApproachClamped((f32*)(this_ + 0x25c), lbl_8053D000, lbl_8053CFF8, lbl_8053CFFC);
            if (*(s32*)(this_ + 0x240) == 1) {
                switch (*(s32*)(this_ + 0x98)) {
                case 0:
                    *(f32*)(this_ + 0x3c) = lbl_8053D004;
                    *(f32*)(this_ + 0x40) = lbl_8053CFD8;
                    *(f32*)(this_ + 0x44) = lbl_8053D008;
                    break;
                case 1:
                    *(f32*)(this_ + 0x3c) = -lbl_8053D004;
                    *(f32*)(this_ + 0x40) = lbl_8053CFD8;
                    *(f32*)(this_ + 0x44) = lbl_8053D008;
                    break;
                case 2:
                    *(f32*)(this_ + 0x3c) = lbl_8053CFD8;
                    *(f32*)(this_ + 0x40) = lbl_8053D004;
                    *(f32*)(this_ + 0x44) = lbl_8053D008;
                    break;
                case 3:
                    *(f32*)(this_ + 0x3c) = lbl_8053CFD8;
                    *(f32*)(this_ + 0x40) = -lbl_8053D004;
                    *(f32*)(this_ + 0x44) = lbl_8053D008;
                    break;
                }
            }
        } else {
            ApproachClamped((f32*)(this_ + 0x258), lbl_8053CFDC, lbl_8053CFF8, lbl_8053CFFC);
            ApproachClamped((f32*)(this_ + 0x25c), lbl_8053CFDC, lbl_8053CFF8, lbl_8053CFFC);
            if (*(f32*)(this_ + 0x14) > 0.0f) {
                *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - lbl_8053CFE0;
            } else {
                *(f32*)(this_ + 0x14) = 0.0f;
                *(f32*)(this_ + 0x3c) = *(f32*)(this_ + 0x40) = *(f32*)(this_ + 0x44) = 0.0f;
                *(f32*)(this_ + 0x258) = lbl_8053CFDC;
                *(f32*)(this_ + 0x25c) = lbl_8053CFDC;
                *(f32*)(this_ + 0x260) = lbl_8053CFDC;
                *(s32*)(this_ + 0x240) = (s32)(lbl_8053CFE4 * gGameContext->rnd.get_ufloat_1()) + 0x1e;
                *(s32*)(this_ + 0x230) = 0;
            }
        }
        break;
    case 3: {
        if (*(f32*)(this_ + 0x14) > 0.0f) {
            *(f32*)(this_ + 0x44) = *(f32*)(this_ + 0x44) - lbl_8053CFE0;
        } else {
            *(f32*)(this_ + 0x14) = 0.0f;
            *(f32*)(this_ + 0x44) = 0.0f;
        }
        if (*(s32*)(this_ + 0x23c) == 0) {
            *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
            *(s32*)(this_ + 0x23c) = 4;
            if (*(s32*)(this_ + 0x244) > 10) {
                *(s32*)(this_ + 0x244) = 0;
                *(s32*)(this_ + 0x230) = 0;
            }
        }
        break;
    }
    case 4:
        *(f32*)(this_ + 0x254) = *(f32*)(this_ + 0x254) + lbl_8053CFF8;
        *(f32*)(this_ + 0x250) = *(f32*)(this_ + 0x250) - lbl_8053D00C;
        if (*(f32*)(this_ + 0x250) < lbl_8053CFF8) {
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053CFDC, 0x2a9, -1, 1, 0, 0, 1);
            SpawnParticleEffect(*(s32*)(this_ + 4), this_ + 0xc, lbl_8053CFDC, 0x2aa, -1, 0, 0, 0, 1);
            Actor_PlaySound(this_, 0x5005f, 0);
            detach__5ActorFv(this_);
        }
        break;
    }
    s32 st = *(s32*)(this_ + 0x230);
    if (st != 3 && st != 1 && st != 2 && st != 4 && *(s32*)(this_ + 0x234) <= 0) {
        *(s32*)(this_ + 0x234) = 8;
        *(s32*)(this_ + 0x244) = *(s32*)(this_ + 0x244) + 1;
        *(s32*)(this_ + 0x244) &= 3;
    }
}
#pragma opt_lifetimes reset
extern const f32 lbl_8053CFD8;
extern const f32 lbl_8053CFDC;
extern const f32 lbl_8053D010;
extern const f32 lbl_8053D014;
extern const f32 lbl_8053D018;
extern const f32 lbl_8053CFE0;
extern const f32 lbl_8053CFE4;
extern const f32 lbl_8053CFE8;
extern const f32 lbl_8053CFEC;
extern const f32 lbl_8053CFF0;
extern const f32 lbl_8053CFF4;
extern const f32 lbl_8053CFF8;
extern const f32 lbl_8053CFFC;
extern const f32 lbl_8053D000;
extern const f32 lbl_8053D004;
extern const f32 lbl_8053D008;
extern "C" s32 fn_801F3D94(void* a, s32 b);
extern "C" u8 Actor_ResolveTerrainCollision(void* a, f32* out, u32 c);
extern "C" void Actor_PlaySound(void* a, s32 id, s32 z);
extern "C" u16 getMapCellType(void* a, s32 b);
extern "C" s32 fn_8023B004(f32* box, s32 room);
extern "C" u8 fn_8023E854(void);
extern "C" void HitPlayerGroup(s32 i, s32 b, f32* p, s32 n);
extern "C" s32 Actor_FindOverlappingPlayer(void* a, f32* b, u32* c, u32 e, s32 d);
extern "C" u8 fn_801F2FAC(void* a);
extern "C" u32 fn_801F2DB4(void* a, u32 b, u32 c, void* buf);
extern "C" void Actor_GetNearestTargetablePlayerDir(void* a, void* outDir, f32* outLen, s32 n);
extern "C" void Actor_FindNearestPlayer(void* unused, s32 idx, u16* angOut, s32* quadOut, f32* distOut, s32* idxOut, s32 sel, s32 mode);
extern "C" void* GetPlayerPosition(s32 i);
extern "C" u8 Actor_SweepTerrainCollision(void* a, u32 id, void* f0C, void* f18, void* p80, f32* out1, f32* out2, u32 c);
extern "C" void ApproachClamped(f32* p, f32 a, f32 b, f32 c);


extern "C" void fn_80144F9C(u8* this_) {
    *(f32*)(this_ + 0x60) = lbl_8053D010;
    *(f32*)(this_ + 0x64) = lbl_8053D010;
    *(f32*)(this_ + 0x68) = lbl_8053D014;
    *(f32*)(this_ + 0x6c) = lbl_8053D014;
    *(f32*)(this_ + 0x80) = lbl_8053D010;
    *(f32*)(this_ + 0x84) = lbl_8053D010;
    *(f32*)(this_ + 0x88) = lbl_8053D014;
    *(f32*)(this_ + 0x8c) = lbl_8053D014;
    *(u32*)(this_ + 0x90) &= 1;
    *(s32*)(this_ + 0x234) = 0;
    *(s32*)(this_ + 0x238) = 0;
    *(s32*)(this_ + 0x23c) = 0;
    *(s32*)(this_ + 0x240) = 0;
    *(s32*)(this_ + 0x244) = 0;
    *(s32*)(this_ + 0x248) = 0;
    *(s32*)(this_ + 0x24c) = 0;
    *(u32*)(this_ + 0xb0) = 0x11101;
    *(s32*)(this_ + 0x244) = (s32)(lbl_8053D018 * gGameContext->rnd.get_ufloat_1());
    *(f32*)(this_ + 0x254) = lbl_8053CFD8;
    *(f32*)(this_ + 0x250) = lbl_8053CFDC;
    *(f32*)(this_ + 0x258) = lbl_8053CFDC;
    *(f32*)(this_ + 0x25c) = lbl_8053CFDC;
    *(f32*)(this_ + 0x260) = lbl_8053CFDC;
    *(s32*)(this_ + 0x230) = 0;
}

// MWCC generates a guarded initializer for the nine JAS pools and registers their destructors.
#include "JSystem/JAudio/JASFakeMatchFSA.h"
