#include "types.h"
#include "Game/ItemBase.h"

// MWCC emits __sinit_AMOS_80140E24_cpp here to initialize the shared JAS pools once.
#include "Game/SinitPoolChain.h"

extern void* lbl_8049F260[];
extern "C" void __dt__5ActorFv(void* this_, int flag);
extern "C" void __dl__FPv(void* p);
extern "C" void* fn_80140E24(void* this_, s16 freeFlag) {
    if (this_ != 0) {
        *(void**)this_ = lbl_8049F260;
        __dt__5ActorFv(this_, 0);
        if (freeFlag > 0) {
            __dl__FPv(this_);
        }
    }
    return this_;
}

extern "C" void Actor_DrawSobSprite(void* a, u8* p2, void* p3, DrawRec* p4, s32 p5, s32 p6, u8 p7, f32 f6, f32 f7);
extern "C" f32 lbl_8053CEA0;
extern "C" f32 lbl_8053CEA4;
extern "C" u8 lbl_80465AC8[];
extern "C" u8 lbl_80465ADC[];
static inline void amosIdentityMtx(f32 m[3][4], f32 one) {
    m[0][0] = one;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = one;
    m[1][2] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = one;
}
extern "C" void fn_80140E84(void* this_) {
    DrawRec r;
    f32 m[3][4];
    s32 p5 = 0;
    s32 p6 = 0;
    f32 one = lbl_8053CEA4;
    m[0][3] = lbl_8053CEA0;
    m[1][3] = lbl_8053CEA0;
    m[2][3] = lbl_8053CEA0;
    r.b20 = 0;
    if (*(s32*)((u8*)this_ + 0x31c) != 0) {
        p6 = 1;
        p5 = 3;
    }
    amosIdentityMtx(m, one);
    r.w18 = m;
    u16 sVar1 = *(u16*)((u8*)this_ + 0x94);
    if (sVar1 == 3 || (u16)(sVar1 - 4) <= 1 || sVar1 == 7) {
        Actor_DrawSobSprite(this_, lbl_80465AC8, (u8*)*(void**)((u8*)this_ + 0x318) + 0x444, &r, 3, p6, 0, 1.0f, 1.0f);
    } else {
        Actor_DrawSobSprite(this_, lbl_80465ADC, (u8*)*(void**)((u8*)this_ + 0x318) + 0x152, &r, p5, p6, 0, 1.0f, 1.0f);
    }
}

#define GAME_ACTOR_USE_SDK_VEC
#include "Game/Actor.h"
#include "JSystem/JGeometry/Box.h"
#include "sdk/stl/math.h"
#include "std/math.h"
extern "C" int fn_801F3D94(void* this_, int = 1);
extern "C" u8 Actor_ResolveTerrainCollision(void* this_, s32 a, s32 b);
extern "C" u8 fn_801F305C(void* this_);
extern "C" s32 Actor_FindOverlappingPlayer(void* this_, s32 a, s32 b, s32 c, s32 d);
extern "C" u8 fn_80237948(s32 a, void* b);
extern "C" void SpawnParticleEffect(s32 obj, void* pos, f32 f, s32 a, s32 b, s32 c, s32 d, s32 e, s32 g);
extern "C" void Actor_PlaySound(void* this_, s32 id, s32 v);
extern "C" void Players_RegisterArea(void* a, s32 b, s32 c);
extern "C" void fn_801EF510(void* this_);
extern "C" f32 lbl_8053CEA8;
extern "C" f32 lbl_8053CEB4;
extern "C" f32 lbl_8053CEB8;
extern "C" const f32 lbl_8053CEBC;
extern "C" f32 lbl_8053CEC0;
extern "C" f32 lbl_8053CEAC;
extern "C" f32 lbl_8053CEB0;

extern "C" u8 Player_IsEnabled(s32);
extern "C" s32 GetPlayerRoom(s32);
extern "C" JGeometry::TVec3f* GetPlayerPosition(s32);
extern "C" void Actor_HitOverlappingPlayers(void*, s32, s32, s32);
extern "C" void Actor_FindNearestPlayer(void*, s32, s32, s32*, s32, s32*, s32, s32);
extern "C" s32 Player_GetFacingByIndex(s32);
extern "C" void Actor_GetNearestTargetablePlayerDir(void*, void*, s32, s32);
extern "C" u8* fn_8020D58C();
extern "C" void fn_8020D7D0(void*, s32);
extern "C" u8 Tile_IsBlockedAt(void*, s32, s32);
extern "C" u16 getMapTileId(void*, s32);
extern "C" void* GetActorPool();
extern "C" s32 ActorPool_ListOfTypeInRoom(void*, u32, s32, void*, s32);
extern "C" s32 fn_80239558(void*, s32, s32);
extern "C" s32 fn_80239470(void*, s32, s32);
extern "C" u8 fn_800FE3EC(void*, s32, void*, s32);
extern "C" void RailRing_CalcVelocity(void*, void*, void*, void*, void*, s32, f32);
extern "C" void* fn_801F8108(void*, u32, s32, f32);
extern "C" void* ActorPool_GetByHandle(void*, void*);
extern "C" void fn_801BEDBC(void*);
extern f32 lbl_8053CEC4, lbl_8053CECC, lbl_8053CEE8;
static const Vec sPushVelocity[4] = {
    { 0.5f, 0.0f, 0.0f },
    { -0.5f, 0.0f, 0.0f },
    { 0.0f, 0.5f, 0.0f },
    { 0.0f, -0.5f, 0.0f },
};
static inline void AMOSsetDirection(JGeometry::TVec3f* dst, const JGeometry::TVec3f& src) {
    dst->x = src.x;
    f32 y = src.y;
    f32 z = src.z;
    dst->y = y;
    dst->z = z;
}
static inline void AMOSnormalize(JGeometry::TVec3f* v) { v->normalize(); }
static inline f32 AMOSsquared(const JGeometry::TVec3f* v) { return v->squared(); }
extern "C" void fn_80141064(u8* this_) {
    s32 room;
    s32 i;
    JGeometry::TVec2f center;
    JGeometry::TBox2f box;
    JGeometry::TVec3f delta;
    JGeometry::TVec3f pos;
    box.i.x=(*(f32*)(this_+0x60)); box.i.y=(*(f32*)(this_+0x64)); box.f.x=(*(f32*)(this_+0x68)); box.f.y=(*(f32*)(this_+0x6c));
    box.addPos((*(f32*)(this_+0xc)), (*(f32*)(this_+0x10)));
    if (fn_801F3D94(this_, 1)) {
        Actor_ResolveTerrainCollision(this_, 0, 0);
        return;
    }
    if ((*(s32*)(this_+0x2f8)) == 2 || (*(s32*)(this_+0x2f8)) == 5) {
        if ((*(u16*)(this_+0x94)) != 3 && (*(u16*)(this_+0x94)) != 5) {
            if (fn_801F305C(this_)) {
                if ((*(s32*)(this_+0x2f8)) != 2) {
                    (*(s32*)(this_+0x318)) = 0;
                    (*(s32*)(this_+0x2f8)) = 2;
                }
                if ((*(s32*)(this_+0x108)) <= 0) Actor_PlaySound(this_, 0x400a1, 0);
                Actor_ResolveTerrainCollision(this_, 0, 0);
                return;
            }
        } else {
            for (room = 0; room < 4; room++) {
                s32 n = Actor_FindOverlappingPlayer(this_, 0, 0, 0, room);
                if (n >= 0) {
                    f32 half = 0.5f;
                    center.set(half * (box.i.x - box.f.x) + box.f.x,
                               half * (box.i.y - box.f.y) + box.f.y);
                    if (fn_80237948(n, &center)) {
                        SpawnParticleEffect((*(s32*)(this_+0x4)), this_+0xc, lbl_8053CEA4, 0x117, 0, 1, 0, 0, 1);
                        SpawnParticleEffect((*(s32*)(this_+0x4)), this_+0xc, lbl_8053CEA4, 0x118, 0, 1, 0, 0, 1);
                        Actor_PlaySound(this_, 0x400d1, 0);
                    }
                }
            }
        }
    }
    switch ((*(s32*)(this_+0x2f8))) {
    case 0:
        Players_RegisterArea(&box, (*(s32*)(this_+0x4)), (*(s32*)(this_+0x198)));
        fn_801EF510(this_);
        if ((*(u16*)(this_+0x94)) == 2) {
            if ((u8)((Actor*)this_)->v11()) {
                Actor_PlaySound(this_, 0x400a0, 0);
                if ((*(u16*)(this_+0x94)) != 3) (*(s32*)(this_+0xbc)) = 2;
                (*(s32*)(this_+0x2f8)) = 1;
                (*(s32*)(this_+0x2fc)) = 60;
            }
        } else {
            for (i=0; i<4; i++) {
                if (!Player_IsEnabled(i)) continue;
                room = (*(s32*)(this_+0x4));
                if (room == GetPlayerRoom(i)) {
                    delta.sub(*GetPlayerPosition(i), (*(JGeometry::TVec3f*)(this_+0xc)));
                    f32 range = lbl_8053CEAC;
                    if ((*(u16*)(this_+0x94)) == 3) range = lbl_8053CEB0;
                    if (JMathInlineVEC::PSVECSquareMag(&delta) < range) {
                        Actor_PlaySound(this_, 0x400a0, 0);
                        if ((*(u16*)(this_+0x94)) != 3) (*(s32*)(this_+0xbc)) = 2;
                        (*(s32*)(this_+0x2f8)) = 1;
                        (*(s32*)(this_+0x2fc)) = 60;
                        return;
                    }
                }
            }
        }
        break;
    case 1:
        --(*(s32*)(this_+0x2fc));
        box = (*(JGeometry::TBox2f*)(this_+0x60));
        box.addPos(*(JGeometry::TVec2f*)(this_+0xc));
        Players_RegisterArea(&box, (*(s32*)(this_+0x4)), (*(s32*)(this_+0x198)));
        if (!((*(s32*)(this_+0x2fc)) & 2)) (*(s32*)(this_+0x318)) ^= 1;
        if ((*(s32*)(this_+0x2fc)) < 0) {
            (*(s32*)(this_+0xb8)) = 1;
            if ((*(u16*)(this_+0x94)) != 3) (*(s32*)(this_+0xb0)) = 0x12205;
            (*(s32*)(this_+0x318)) = 0;
            (*(s32*)(this_+0x2f8)) = 2;
        }
        break;
    case 2:
        if ((*(s32*)(this_+0x300)) > 0) --(*(s32*)(this_+0x300));
        (*(f32*)(this_+0x44)) += lbl_8053CEB4;
        (*(JGeometry::TVec3f*)(this_+0xc)).add((*(JGeometry::TVec3f*)(this_+0x3c)));
        if ((*(f32*)(this_+0x14)) <= 0.0f) {
            pos.set(*(JGeometry::TVec3f*)(this_+0xc));
            pos.y += lbl_8053CEB8;
            if ((*(s32*)(this_+0x304))) {
                if ((*(u16*)(this_+0x94)) == 3 || (*(u16*)(this_+0x94)) == 4)
                    SpawnParticleEffect((*(s32*)(this_+0x4)), &pos, lbl_8053CEBC, 0x3cf, 0, 0, 0, 0, 1);
                else
                    SpawnParticleEffect((*(s32*)(this_+0x4)), &pos, lbl_8053CEA4, 0x3cf, 0, 0, 0, 0, 1);
                Actor_PlaySound(this_, 0x40007, 0);
            }
            (*(s32*)(this_+0x304)) = 1;
            (*(f32*)(this_+0x14)) = 0.0f;
            if ((*(u16*)(this_+0x94)) == 3 || (*(u16*)(this_+0x94)) == 4) {
                s32 a=-1, b=-1;
                Actor_FindNearestPlayer(this_, (*(s32*)(this_+0x198)), 0, &a, 0, &b, 0, 0);
                bool blocked=false;
                if (b < 0) blocked=true;
                else if (a != Player_GetFacingByIndex(b)) blocked=true;
                if (blocked == true) {
                    (*(s32*)(this_+0x304)) = 0;
                    (*(JGeometry::TVec3f*)(this_+0x3c)).zero();
                    box = (*(JGeometry::TBox2f*)(this_+0x60));
                    box.addPos(*(JGeometry::TVec2f*)(this_+0xc));
                    Players_RegisterArea(&box, (*(s32*)(this_+0x4)), (*(s32*)(this_+0x198)));
                    fn_801EF510(this_);
                    Actor_HitOverlappingPlayers(this_, -100, -1, 1);
                    Actor_ResolveTerrainCollision(this_, 0, 0);
                    return;
                }
            }
            Actor_GetNearestTargetablePlayerDir(this_, &pos, 0, 0);
            pos.scale(lbl_8053CEA8);
            f32 z = 2.0f;
            (*(f32*)(this_+0x3c)) = pos.x;
            (*(f32*)(this_+0x40)) = pos.y;
            (*(f32*)(this_+0x44)) = z;
        }
        Actor_HitOverlappingPlayers(this_, -100, -1, 1);
        Actor_ResolveTerrainCollision(this_, 0, 0);
        break;
    case 3: {
        room = (*(s32*)(this_+0x198));
        u8* manager = fn_8020D58C();
        fn_8020D7D0(manager + manager[0]*0x784 + 4, room);
        fn_801EF510(this_);
        if ((int)(*(u16*)(this_+0x94)) == 6 || (int)(*(u16*)(this_+0x94)) == 7) {
            box = (*(JGeometry::TBox2f*)(this_+0x60));
            box.addPos(*(JGeometry::TVec2f*)(this_+0xc));
            Players_RegisterArea(&box, (*(s32*)(this_+0x4)), (*(s32*)(this_+0x198)));
            return;
        }
        if (PSVECDistance(&(*(JGeometry::TVec3f*)(this_+0xc)), &(*(JGeometry::TVec3f*)(this_+0x320))) >= lbl_8053CEC0) {
            (*(f32*)(this_+0xc)) = ((s32((*(f32*)(this_+0xc))) + 4) / 8) * 8;
            (*(f32*)(this_+0x10)) = ((s32((*(f32*)(this_+0x10))) + 4) / 8) * 8;
            (*(JGeometry::TVec3f*)(this_+0x320)) = (*(JGeometry::TVec3f*)(this_+0xc));
            (*(f32*)(this_+0x3c)) = 0.0f; (*(f32*)(this_+0x40)) = 0.0f; (*(f32*)(this_+0x44)) = 0.0f;
            JGeometry::TBox2f b;
b.set(*(JGeometry::TBox2f*)(this_+0x60));
            b.addPos(*(JGeometry::TVec2f*)(this_+0xc));
            Players_RegisterArea(&b, (*(s32*)(this_+0x4)), (*(s32*)(this_+0x198)));
            (*(JGeometry::TVec3f*)(this_+0x18)) = (*(JGeometry::TVec3f*)(this_+0xc));
            (*(s32*)(this_+0x300)) = 8;
            return;
        }
        if (((*(f32*)(this_+0x3c)) != lbl_8053CEA0 || (*(f32*)(this_+0x40)) != lbl_8053CEA0) && Actor_ResolveTerrainCollision(this_,0,0)) {
            (*(f32*)(this_+0xc)) = ((s32((*(f32*)(this_+0xc))) + 4) / 8) * 8;
            (*(f32*)(this_+0x10)) = ((s32((*(f32*)(this_+0x10))) + 4) / 8) * 8;
            (*(JGeometry::TVec3f*)(this_+0x320)) = (*(JGeometry::TVec3f*)(this_+0xc));
            (*(f32*)(this_+0x3c)) = 0.0f; (*(f32*)(this_+0x40)) = 0.0f; (*(f32*)(this_+0x44)) = 0.0f;
            JGeometry::TBox2f b;
b.set(*(JGeometry::TBox2f*)(this_+0x60));
            b.addPos(*(JGeometry::TVec2f*)(this_+0xc));
            Players_RegisterArea(&b, (*(s32*)(this_+0x4)), (*(s32*)(this_+0x198)));
            (*(JGeometry::TVec3f*)(this_+0x18)) = (*(JGeometry::TVec3f*)(this_+0xc));
            (*(s32*)(this_+0x300)) = 8;
            (*(JGeometry::TVec3f*)(this_+0x3c)).zero();
        } else {
            JGeometry::TVec3f oldPos((*(JGeometry::TVec3f*)(this_+0xc)));
            JGeometry::TVec3f oldVel((*(JGeometry::TVec3f*)(this_+0x3c)));
            f32 sq = (*(JGeometry::TVec3f*)(this_+0x3c)).squared();
            if (!(sq <= JGeometry::TUtilf::epsilon())) {
                f32 inv = JGeometry::TUtilf::inv_sqrt(sq);
                (*(JGeometry::TVec3f*)(this_+0x3c)).scale(inv);
            }
            if ((*(s32*)(this_+0x314)) >= 0) (*(JGeometry::TVec3f*)(this_+0x3c)).scale(lbl_8053CECC);
            else if ((*(s32*)(this_+0x310)) >= 0) (*(JGeometry::TVec3f*)(this_+0x3c)).scale(lbl_8053CEB8);
            else (*(JGeometry::TVec3f*)(this_+0x3c)).zero();
            (*(f32*)(this_+0xc)) += (*(f32*)(this_+0x3c));
            (*(f32*)(this_+0x10)) += (*(f32*)(this_+0x40));
            (*(JGeometry::TVec3f*)(this_+0x3c)).set(oldVel);
            f32 half = 0.5f;
            center.set(half*(box.i.x-box.f.x)+box.f.x,
                       half*(box.i.y-box.f.y)+box.f.y);
            if (Tile_IsBlockedAt(this_+0xc, (*(s32*)(this_+0x4)), 0) == 1 || getMapTileId(this_+0xc, (*(s32*)(this_+0x4))) == 0x8f) {
                (*(JGeometry::TVec3f*)(this_+0x3c)).zero();
            } else if ((*(f32*)(this_+0x3c)) != lbl_8053CEA0 || (*(f32*)(this_+0x40)) != lbl_8053CEA0) {
                u8* actors[1024];
                s32 count = ActorPool_ListOfTypeInRoom(GetActorPool(), 0x414d4f53, (*(s32*)(this_+0x4)), actors, -1);
                for (s32 i=0; i<count; i++) {
                    u8* other=actors[i];
                    if (other && other) {
                        if (*(s32*)(other+0x198) != (*(s32*)(this_+0x198))) {
                            f32 dx=*(f32*)(other+0xc)-(*(f32*)(this_+0xc));
                            f32 dy=*(f32*)(other+0x10)-(*(f32*)(this_+0x10));
                            if (std::sqrtf(dx*dx+dy*dy) < lbl_8053CEB8) {
                                (*(JGeometry::TVec3f*)(this_+0x3c)).zero();
                                break;
                            }
                        }
                    }
                }
            }
            (*(JGeometry::TVec3f*)(this_+0xc)).set(oldPos);
            (*(JGeometry::TVec3f*)(this_+0xc)).add((*(JGeometry::TVec3f*)(this_+0x3c)));
        }
        if ((*(s32*)(this_+0x30c)) < 2 && ((*(f32*)(this_+0x3c)) != lbl_8053CEA0 || (*(f32*)(this_+0x40)) != lbl_8053CEA0)) {
            ++(*(s32*)(this_+0x30c));
            if ((*(s32*)(this_+0x30c)) == 2) Actor_PlaySound(this_, 0x30004, 0);
        }
        JGeometry::TBox2f b;
b.set(*(JGeometry::TBox2f*)(this_+0x60));
        b.addPos(*(JGeometry::TVec2f*)(this_+0xc));
        Players_RegisterArea(&b, (*(s32*)(this_+0x4)), (*(s32*)(this_+0x198)));
        if ((*(s32*)(this_+0x300)) > 0) --(*(s32*)(this_+0x300));
        else if ((*(s32*)(this_+0x300)) == 0 && (*(JGeometry::TVec3f*)(this_+0x3c)).isZero()) {
            int dir=-1;
            (*(s32*)(this_+0x310)) = fn_80239558(&b, (*(s32*)(this_+0x4)), (*(s32*)(this_+0x198)));
            if ((*(s32*)(this_+0x310)) >= 0) {
                dir = Player_GetFacingByIndex((*(s32*)(this_+0x310)));
                (*(s32*)(this_+0x314)) = -1;
            } else {
                (*(s32*)(this_+0x314)) = fn_80239470(&b,(*(s32*)(this_+0x4)),(*(s32*)(this_+0x198)));
                if ((*(s32*)(this_+0x314)) >= 0) {
                    (*(s32*)(this_+0x310)) = -1;
                    dir = Player_GetFacingByIndex((*(s32*)(this_+0x314)));
                    if (dir == 0) dir = 1;
                    else if (dir == 1) dir = 0;
                    else if (dir == 2) dir = 3;
                    else if (dir == 3) dir = 2;
                }
            }
            if (dir >= 0 && dir < 4) {
                *(s32*)(this_+0x30c) = 0;
                *(f32*)(this_+0x3c) = sPushVelocity[dir].x;
                *(f32*)(this_+0x40) = sPushVelocity[dir].y;
                *(f32*)(this_+0x44) = sPushVelocity[dir].z;
                (*(JGeometry::TVec3f*)(this_+0x320)).set((*(JGeometry::TVec3f*)(this_+0xc)));
            }
        }
        break;
    }
    case 4: {
        if (!((u8(*)(void*,s32,JGeometry::TVec3f,s32))fn_800FE3EC)(this_+0x230, (*(s32*)(this_+0x308)), (*(JGeometry::TVec3f*)(this_+0xc)), (*(s32*)(this_+0x4)))) break;
        (*(s32*)(this_+0x2f8)) = 5;
    }
    case 5:
        if ((*(u32*)(this_+0x90) >> 27) && (u8)((Actor*)this_)->v11()) {
            ((Actor*)this_)->v07();
            return;
        }
        fn_801EF510(this_);
        (*(f32*)(this_+0x44)) += lbl_8053CEB4;
        (*(JGeometry::TVec3f*)(this_+0xc)).add((*(JGeometry::TVec3f*)(this_+0x3c)));
        if ((*(f32*)(this_+0x14)) <= 0.0f) {
            (*(f32*)(this_+0x14)) = 0.0f;
            JGeometry::TVec3f p;
 p.x=(*(f32*)(this_+0xc)); p.y=(*(f32*)(this_+0x10)); p.z=(*(f32*)(this_+0x14));
            p.y += 8.0f;
            if ((*(s32*)(this_+0x304))) {
                SpawnParticleEffect((*(s32*)(this_+0x4)), &p, lbl_8053CEBC, 0x3cf, 0,0,0,0,1);
                Actor_PlaySound(this_,0x40007,0);
            }
            (*(s32*)(this_+0x304))=1;
            JGeometry::TVec3f vel;
            vel.setAll(0.0f);
            s32 room=(*(s32*)(this_+0x4));
                        s16 result;
            ((void(*)(void*,JGeometry::TVec3f,void*,void*,void*,s32,f32))RailRing_CalcVelocity)(this_+0x230,(*(JGeometry::TVec3f*)(this_+0xc)),&vel,&room,&result,0x200,0.3f);
            (*(f32*)(this_+0x3c))=vel.x; (*(f32*)(this_+0x40))=vel.y; (*(f32*)(this_+0x44))=lbl_8053CEBC;
        }
        Actor_HitOverlappingPlayers(this_,-100,-1,1);
        Actor_ResolveTerrainCollision(this_,0,0);
        void* obj = fn_801F8108(this_,0x4c4e424d,-1,lbl_8053CEC4);
        if(obj) {
            obj = ActorPool_GetByHandle(GetActorPool(),obj);
            if(obj) fn_801BEDBC(obj);
        }
        break;
    }
}
#pragma peephole reset
extern f32 lbl_8053CEB8;
extern f32 lbl_8053CEF8;
extern f32 lbl_8053CEFC;
extern f32 lbl_8053CF00;
extern f32 lbl_8053CF04;
extern f32 lbl_8053CF08;
extern f32 lbl_8053CF0C;
extern f32 lbl_8053CF10;
extern f32 lbl_8053CF14;
extern f32 lbl_8053CF18;
extern f32 lbl_8053CF1C;
extern f32 lbl_8053CF20;
extern "C" void fn_80142224(u8* this_) {
    *(f32*)(this_ + 0x60) = -7.0f;
    *(f32*)(this_ + 0x64) = -7.0f;
    *(f32*)(this_ + 0x68) = 7.0f;
    *(f32*)(this_ + 0x6c) = 7.0f;
    *(f32*)(this_ + 0x70) = -12.0f;
    *(f32*)(this_ + 0x74) = -16.0f;
    *(f32*)(this_ + 0x78) = 12.0f;
    *(f32*)(this_ + 0x7c) = 12.0f;
    *(f32*)(this_ + 0x80) = -7.0f;
    *(f32*)(this_ + 0x84) = -7.0f;
    *(f32*)(this_ + 0x88) = 7.0f;
    *(f32*)(this_ + 0x8c) = 7.0f;
    *(u32*)(this_ + 0x300) = 0;
    *(u32*)(this_ + 0x30c) = 0;
    *(u32*)(this_ + 0xb0) = 0xa040004;
    *(s32*)(this_ + 0x310) = -1;
    *(s32*)(this_ + 0x314) = -1;
    *(s32*)(this_ + 0x31c) = (*(u32*)(this_ + 0x90) >> 4) & 1;
    if (*(s32*)(this_ + 0x31c) != 0) {
        *(f32*)(this_ + 0x60) = -12.0f;
        *(f32*)(this_ + 0x64) = -12.0f;
        *(f32*)(this_ + 0x68) = 12.0f;
        *(f32*)(this_ + 0x6c) = 12.0f;
        *(s32*)(this_ + 0xc0) = 3;
    }
    *(u16*)(this_ + 0x94) = *(u32*)(this_ + 0x90) & 0xf;
    *(u32*)(this_ + 0x308) = (*(u32*)(this_ + 0x90) >> 8) & 0xff;
    *(s32*)(this_ + 0x318) = 1;
    *(s32*)(this_ + 0x304) = 0;
    *(s32*)(this_ + 0xbc) = 3;

    if (*(u16*)(this_ + 0x94) == 3 || (u16)(*(u16*)(this_ + 0x94) - 4) <= 1 || *(u16*)(this_ + 0x94) == 7) {
        *(s32*)(this_ + 0xc0) = 3;
        *(f32*)(this_ + 0x60) = -14.0f;
        *(f32*)(this_ + 0x64) = -20.0f;
        *(f32*)(this_ + 0x68) = 14.0f;
        *(f32*)(this_ + 0x6c) = 6.0f;
        *(f32*)(this_ + 0x80) = -14.0f;
        *(f32*)(this_ + 0x84) = -20.0f;
        *(f32*)(this_ + 0x88) = 14.0f;
        *(f32*)(this_ + 0x8c) = 6.0f;
        *(f32*)(this_ + 0x70) = -16.0f;
        *(f32*)(this_ + 0x74) = -22.0f;
        *(f32*)(this_ + 0x78) = 16.0f;
        *(f32*)(this_ + 0x7c) = 8.0f;
    }
    *(s32*)(this_ + 0x2f8) = 3;

    switch (*(u16*)(this_ + 0x94)) {
    case 1:
    case 4:
    case 6:
    case 7:
        *(u8*)(this_ + 0x196) = 1;
        *(u8*)(this_ + 0x1a8) = 0;
        return;
    case 5:
        *(u8*)(this_ + 0x196) = 1;
        *(u8*)(this_ + 0x1a8) = 0;
        *(s32*)(this_ + 0xb8) = 1;
        *(s32*)(this_ + 0x318) = 0;
        *(s32*)(this_ + 0x2f8) = 4;
        return;
    case 3:
        *(u8*)(this_ + 0x196) = 1;
    default:
        *(s32*)(this_ + 0xb8) = 1;
        *(s32*)(this_ + 0x2f8) = 0;
        return;
    }
}

